#define _WIN32_WINNT 0x0A00
#define NOMINMAX
#include <windows.h>
#include <cstdio>
static DWORD WINAPI run(void*){
    ULONG_PTR low=0,high=0;
    GetCurrentThreadStackLimits(&low,&high);
    return high-low<=65536?0:4;
}
int main(int argc,char** argv){
    SetErrorMode(SEM_NOGPFAULTERRORBOX | SEM_FAILCRITICALERRORS);
    auto lib=LoadLibraryA(argc>1?argv[1]:".\\ViceVehicleArmor.asi");
    if(!lib){printf("Load failed %lu\n",GetLastError());return 1;}
    printf("loaded %p; testing 64 KiB threads\n",lib);fflush(stdout);
    for(int i=0;i<100;i++){
        HANDLE t=CreateThread(nullptr,65536,run,nullptr,STACK_SIZE_PARAM_IS_A_RESERVATION,nullptr);
        if(!t||WaitForSingleObject(t,4000)!=WAIT_OBJECT_0)return 2;
        DWORD code=0;if(!GetExitCodeThread(t,&code)||code!=0)return 3;
        CloseHandle(t);
    }
    puts("100 small-stack threads OK");
    return !FreeLibrary(lib);
}

