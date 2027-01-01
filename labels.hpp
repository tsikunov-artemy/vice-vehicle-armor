#pragma once
#include "offer.hpp"
#include <atomic>
#include <array>
// Game text entries have process lifetime. Build before publishing the lookup.
struct LocalEntry { const void* const* vtable; const char* words; };
static_assert(sizeof(LocalEntry)==16);
struct LabelRow {
    uint32_t key{};
    LocalEntry text{};
    std::atomic<unsigned> hits{0};
};
static std::array<LabelRow,5+2*std::size(products)> labels;
static bool prepareLabels(const void* const* vt){
    size_t i=0;
    auto add=[&](uint32_t key){
        if(!key||i>=labels.size()||!armourLabel(key))return false;
        for(size_t j=0;j<i;++j)if(labels[j].key==key)return false;
        labels[i].key=key;
        labels[i++].text={vt,armourLabel(key)};
        return true;
    };
    for(auto key:{armourTab,glassList,tyreList,bodyList,kModShopGlassItem}) if(!add(key))return false;
    for(const auto& row:products) if(!add(modshop_joaat(row.id))||!add(row.part))return false;
    return i==labels.size();
}
static LocalEntry* labelFor(uint32_t key){
    for(auto& row:labels) if(row.key==key && key){
        row.hits.fetch_add(1,std::memory_order_relaxed);
        return &row.text;
    }
    return nullptr;
}

