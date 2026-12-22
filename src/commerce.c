#include "commerce.h"
static const AetherClothingDef s_clothes[AETHER_CLOTHING_COUNT]={
 {"Street Casual","Outfit",0},{"Urban Tactical","Outfit",1200},
 {"Black Runner","Outfit",1800},{"Aegis Disguise","Outfit",2400},
 {"Meridian Coat","Outfit",3200},{"Crimson Apex","Outfit",5000},
 {"Night Hunter","Outfit",4200},{"Ironhaven Gear","Outfit",2800},
 {"Sovereign Form","Outfit",9000},{"Formal Suit","Outfit",3500}
};
static const AetherVehicleDef s_vehicles[AETHER_VEHICLE_COUNT]={
 {"Veyra Compact",6500,1.00f,8,AETHER_VEHICLE_CAR,4},
 {"Ironclad Sedan",11000,1.12f,7,AETHER_VEHICLE_CAR,5},
 {"Rift Sport Coupe",18000,1.42f,9,AETHER_VEHICLE_CAR,2},
 {"Meridian Utility SUV",15000,1.08f,8,AETHER_VEHICLE_CAR,5},
 {"Ironhaven Pickup",13500,0.96f,7,AETHER_VEHICLE_CAR,4},
 {"Aegis Interceptor",26000,1.35f,6,AETHER_VEHICLE_CAR,4},
 {"Veyra Hyper GT",42000,1.65f,8,AETHER_VEHICLE_CAR,2},
 {"Eden Rally Wagon",22000,1.28f,8,AETHER_VEHICLE_CAR,4},
 {"Street Fang 600",9000,1.55f,8,AETHER_VEHICLE_MOTORCYCLE,2},
 {"Nightblade Sport",14500,1.82f,7,AETHER_VEHICLE_MOTORCYCLE,2},
 {"Ironclad Cruiser",12500,1.18f,9,AETHER_VEHICLE_MOTORCYCLE,2},
 {"Rift Dirt Runner",8500,1.38f,8,AETHER_VEHICLE_MOTORCYCLE,1},
 {"Meridian Touring",19500,1.30f,9,AETHER_VEHICLE_MOTORCYCLE,2},
 {"Aegis Pursuit Bike",23000,1.72f,7,AETHER_VEHICLE_MOTORCYCLE,2}
};
static const AetherHomeDef s_homes[AETHER_HOME_COUNT]={
 {"Eden Studio Apartment",12000,1,1},
 {"Veyra City Apartment",28000,2,2},
 {"Ironhaven Loft",42000,3,3},
 {"Central Penthouse",85000,4,5},
 {"Hillside Safehouse",60000,3,4}
};
void aether_commerce_init(AetherCommerce *s)
{
 s->credits=8000; s->last_rewarded_kill=0; s->clothing_owned=1u;
 s->vehicles_owned=0; s->homes_owned=0; s->equipped_clothing=0;
 s->selected_vehicle=AETHER_NO_SELECTION; s->current_home=AETHER_NO_SELECTION;
 s->garage_capacity=1; s->menu_open=0;
}
void aether_commerce_update_rewards(AetherCommerce *s,u32 kills)
{
 if(kills>s->last_rewarded_kill){
  s->credits+=(kills-s->last_rewarded_kill)*120u;
  s->last_rewarded_kill=kills;
 }
}
void aether_commerce_mission_reward(AetherCommerce *s,u32 credits){s->credits+=credits;}
int aether_commerce_buy_clothing(AetherCommerce *s,u8 id)
{
 const AetherClothingDef *d;
 if(id>=AETHER_CLOTHING_COUNT)return 0;
 if(s->clothing_owned&(1u<<id))return 1;
 d=&s_clothes[id]; if(s->credits<d->price)return 0;
 s->credits-=d->price; s->clothing_owned=(u16)(s->clothing_owned|(1u<<id)); return 1;
}
int aether_commerce_equip_clothing(AetherCommerce *s,u8 id)
{
 if(id>=AETHER_CLOTHING_COUNT || !(s->clothing_owned&(1u<<id)))return 0;
 s->equipped_clothing=id; return 1;
}
int aether_commerce_buy_vehicle(AetherCommerce *s,u8 id)
{
 const AetherVehicleDef *d;
 u8 owned=0,i;
 if(id>=AETHER_VEHICLE_COUNT)return 0;
 if(s->vehicles_owned&(1u<<id))return 1;
 for(i=0;i<AETHER_VEHICLE_COUNT;i++)if(s->vehicles_owned&(1u<<i))owned++;
 if(owned>=s->garage_capacity)return 0;
 d=&s_vehicles[id]; if(s->credits<d->price)return 0;
 s->credits-=d->price; s->vehicles_owned=(u16)(s->vehicles_owned|(1u<<id));
 s->selected_vehicle=id; return 1;
}
int aether_commerce_select_vehicle(AetherCommerce *s,u8 id)
{
 if(id>=AETHER_VEHICLE_COUNT || !(s->vehicles_owned&(1u<<id)))return 0;
 s->selected_vehicle=id; return 1;
}
int aether_commerce_buy_home(AetherCommerce *s,u8 id)
{
 const AetherHomeDef *d;
 if(id>=AETHER_HOME_COUNT)return 0;
 if(s->homes_owned&(1u<<id))return 1;
 d=&s_homes[id]; if(s->credits<d->price)return 0;
 s->credits-=d->price; s->homes_owned=(u8)(s->homes_owned|(1u<<id));
 s->garage_capacity=(u8)(s->garage_capacity+d->garage_slots);
 s->current_home=id; return 1;
}
int aether_commerce_set_home(AetherCommerce *s,u8 id)
{
 if(id>=AETHER_HOME_COUNT || !(s->homes_owned&(1u<<id)))return 0;
 s->current_home=id; return 1;
}
const AetherClothingDef *aether_commerce_clothing(u8 id){return id<AETHER_CLOTHING_COUNT?&s_clothes[id]:0;}
const AetherVehicleDef *aether_commerce_vehicle(u8 id){return id<AETHER_VEHICLE_COUNT?&s_vehicles[id]:0;}
const AetherHomeDef *aether_commerce_home(u8 id){return id<AETHER_HOME_COUNT?&s_homes[id]:0;}
