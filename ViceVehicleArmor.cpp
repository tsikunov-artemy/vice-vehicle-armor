#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "labels.hpp"
#include <cstring>
#include <cstdio>
#include <vise/jump_hook.hpp>
static std::atomic<void*> originalText{nullptr};
static const char* textLookup(void* context,uint32_t key,uint8_t raw){
    if(auto entry=labelFor(key))return entry->words;
    using Fn=const char*(*)(void*,uint32_t,uint8_t);
    auto fn=reinterpret_cast<Fn>(originalText.load(std::memory_order_acquire));
    return fn?fn(context,key,raw):nullptr;
}
static wchar_t logfile[32768];
static void report(const char* msg){
    if(auto f=_wfopen(logfile,L"a")){fprintf(f,"%s\n",msg);fclose(f);}
}
static bool readSelf(uintptr_t address,void* out,size_t len){
    SIZE_T got=0;
    return ReadProcessMemory(GetCurrentProcess(),(void*)address,out,len,&got)&&got==len;
}
static bool gameAt(uintptr_t b){
    IMAGE_DOS_HEADER d{};
    IMAGE_NT_HEADERS64 n{};
    return readSelf(b,&d,sizeof d)&&d.e_magic==IMAGE_DOS_SIGNATURE&&d.e_lfanew>0&&d.e_lfanew<65536
        &&readSelf(b+d.e_lfanew,&n,sizeof n)&&n.Signature==IMAGE_NT_SIGNATURE
        &&n.FileHeader.Machine==IMAGE_FILE_MACHINE_AMD64
        &&n.FileHeader.TimeDateStamp==kPsoModShopCoffTimestamp
        &&n.OptionalHeader.SizeOfImage==kPsoModShopImageSize;
}
static uintptr_t locate(){
    if(gameAt(0x140000000ull)) return 0x140000000ull;
    MEMORY_BASIC_INFORMATION q{};
    for(uintptr_t pos=0;VirtualQuery((void*)pos,&q,sizeof q);){
        auto base=(uintptr_t)q.BaseAddress;
        if(q.State==MEM_COMMIT&&q.BaseAddress==q.AllocationBase&&!(q.Protect&(PAGE_NOACCESS|PAGE_GUARD))&&gameAt(base)) return base;
        pos=base+q.RegionSize;
        if(pos<=base) break;
    }
    return 0;
}
static std::atomic<void*> originalEntry{nullptr};
static void* localizedLookup(void* table,uint32_t key,uint8_t exact,void* found){
    if(auto entry=labelFor(key)){
        constexpr uint64_t anyTable=0xFFFFFFFEA5B67FD4ull;
        if(table)std::memcpy(table,&anyTable,sizeof anyTable);
        if(found)std::memcpy(found,&anyTable,sizeof anyTable);
        return entry;
    }
    using Fn=void*(*)(void*,uint32_t,uint8_t,void*);
    auto fn=reinterpret_cast<Fn>(originalEntry.load(std::memory_order_acquire));
    return fn?fn(table,key,exact,found):nullptr;
}
static void registerEntries(uintptr_t b){
    auto vt=reinterpret_cast<const void* const*>(b+0x6501A20u);
    uintptr_t getter=0;
    bool valid=readSelf(b+0x6501A28u,&getter,sizeof getter)&&getter==b+0x3756770u;
    if(!prepareLabels(valid?vt:nullptr)||!valid){report("Localized text table mismatch");return;}
    constexpr uint8_t bytes[]={0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x56,0x57,0x55,0x53,0x48,0x83,0xEC,0x78};
    auto* hook=new InlineHook;
    std::string err;
    if(!hook->install((void*)(b+0x37580D0u),(void*)&localizedLookup,bytes,sizeof bytes,&err,&originalEntry)){
        report("Localized lookup unavailable");report(err.c_str());
    }else report("Localized lookup ready");
}
static DWORD WINAPI startup(void*){
    try{
        if(auto f=_wfopen(logfile,L"w")){fputs("Vice Vehicle Armor 1.1.0 | GTA VI 1.0.2.1\n",f);fclose(f);}
        uintptr_t b=0;
        for(int i=0;i<300&&!b;++i){b=locate();if(!b) Sleep(100);}
        if(!b){report("Supported game image not found");return 0;}
        auto* registry=new ModShopRegistry;
        std::string err;
        if(!registry->add(armourOffer(),err)||!registry->install_hooks((void*)b,kPsoModShopImageSize,kPsoModShopCoffTimestamp,&err)){
            report(err.c_str());return 0;
        }
        constexpr uint8_t bytes[]={0x56,0x57,0x53,0x48,0x83,0xEC,0x40,0x45,0x31,0xC9,0x31,0xF6};
        registerEntries(b);
        auto* titles=new JumpHook;
        if(!titles->install((void*)(b+0x0375D280u),(void*)&textLookup,bytes,7,std::nullopt,&err,&originalText)){
            report("Cannot register Russian labels");report(err.c_str());
        }
        report("Glass, tyres and stock body armor I-IV. Ready. Waiting for shop tables.");
        unsigned last=0;
        std::array<bool,labels.size()> seen{};
        for(unsigned i=0;;++i){
            Sleep(200);
            for(size_t n=0;n<labels.size();++n){
                if(!seen[n]&&labels[n].hits.load(std::memory_order_relaxed)){
                    seen[n]=true;
                    char msg[160];
                    snprintf(msg,sizeof msg,"label %08X %s",labels[n].key,labels[n].text.words);
                    report(msg);
                }
            }
            auto s=registry->get_stats();
            if(s.reader_calls==last)continue;
            last=s.reader_calls;
            char line[180];
            snprintf(line,sizeof line,"tables=%u edited=%u rejected=%u mask=0x%02X parts=%d kits=%d",last,s.files_edited,s.files_rejected,s.edited_mask,
                !!(s.edited_mask&VISE_MODSHOP_EDIT_BIT_PARTS),!!(s.edited_mask&VISE_MODSHOP_EDIT_BIT_CARS));
            report(line);
        }

    }catch(...){report("Startup error");}
    return 0;
}
BOOL WINAPI DllMain(HINSTANCE h,DWORD reason,LPVOID){
    if(reason==DLL_PROCESS_ATTACH){
        static wchar_t host[32768]; // DLL_PROCESS_ATTACH only. Keep thread notifications stack-small.
        const DWORD length=GetModuleFileNameW(nullptr,host,32768); if(!length||length>=32768)return TRUE;
        auto name=wcsrchr(host,L'\\');
        if(!name||(_wcsicmp(name+1,L"vodka.exe")&&_wcsicmp(name+1,L"tequila.exe")))return TRUE;
        DWORD n=GetModuleFileNameW(h,logfile,32768);
        if(!n||n>32760)return TRUE;
        wcscpy(logfile+n,L".log");
        HMODULE keep;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,(LPCWSTR)h,&keep))return TRUE;
        if(HANDLE t=CreateThread(nullptr,0,startup,nullptr,0,nullptr))CloseHandle(t);
    }
    return TRUE;
}


void workshopReport(const char* line){report(line);}






