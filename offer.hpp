#pragma once
#include <vise/modshop_tables.hpp>
#include <vise_game.hpp>
using namespace vise::core;
constexpr auto armourTab=modshop_joaat("wg_armour_tab");
constexpr auto tyreList=modshop_joaat("wg_tyre_list");
constexpr auto bodyList=modshop_joaat("wg_body_list");
constexpr auto glassList=kModShopGlassList;
struct Product { const char* id; uint32_t part,slot,list,price; const char* title; };
constexpr Product products[]={
    {"wg_glass",kModShopGlassPart,kModShopWindowSlot,glassList,2500,"Бронированные стёкла"},
    {"wg_tyres",kModShopTyrePart,kModShopTyreSlot,tyreList,1800,"Пулестойкие шины"},
    {"wg_body_1",0xCDFB47AB,kModShopChassisSlot,bodyList,3000,"Броня кузова I"},
    {"wg_body_2",0xDB37E224,kModShopChassisSlot,bodyList,6000,"Броня кузова II"},
    {"wg_body_3",0xF9951EE2,kModShopChassisSlot,bodyList,10000,"Броня кузова III"},
    {"wg_body_4",0x06F8B9A9,kModShopChassisSlot,bodyList,15000,"Броня кузова IV"}
};
static const char* armourLabel(uint32_t key){
    switch(key){
        case armourTab:return "Бронирование";
        
        case glassList:return "Стёкла";
        case kModShopGlassItem:return products[0].title;
        case tyreList:return "Шины";
        case bodyList:return "Кузов";
    }
    for(const auto& row:products) if(key==modshop_joaat(row.id)||key==row.part)return row.title;
    return nullptr;
}
static ModShopMod armourOffer(){
    ModShopMod m;
    m.id="workshop-glass";
    m.tab=armourTab;
    for(const auto& row:products){
        ModShopPart p;
        p.id=row.id;
        p.item=row.part==kModShopGlassPart?kModShopGlassItem:modshop_joaat(row.id);
        p.part=row.part;
        p.slot=row.slot;
        p.category=kModShopGlassCategory;
        p.stock_part=true;
        p.list=row.list;
        p.clone_from_glass_list=row.list==glassList;
        p.offer_group=p.clone_from_glass_list?kModShopBesideGlassGroup:kModShopBesideBumperGroup;
        p.offer_anchor=p.clone_from_glass_list?0u:kModShopBullList;
        p.offer_after=1;
        p.name_label=modshop_joaat(row.id);
        if(!p.clone_from_glass_list){

            p.has_price=true;
            p.price=row.price;
        }
        m.parts.push_back(p);
    }
    for(auto name:std::initializer_list<const char*>{
#include "models.inc"
    }) m.models.push_back(vise::game::model_hash64(name));
    return m;
}


