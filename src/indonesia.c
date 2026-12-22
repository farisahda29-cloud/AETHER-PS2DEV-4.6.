#include "indonesia.h"
#include <string.h>
static const AetherIndonesiaProvince s_provinces[AETHER_ID_PROVINCE_COUNT] = {
{0,0,"Aceh","Banda Aceh","Masjid Raya Baiturrahman",105,112},
{1,0,"Sumatera Utara","Medan","Danau Toba",135,150},
{2,0,"Sumatera Barat","Padang","Jam Gadang Bukittinggi",125,205},
{3,0,"Riau","Pekanbaru","Istana Siak",165,185},
{4,0,"Jambi","Jambi","Candi Muaro Jambi",175,245},
{5,0,"Sumatera Selatan","Palembang","Jembatan Ampera",195,285},
{6,0,"Bengkulu","Bengkulu","Pantai Panjang",145,285},
{7,0,"Lampung","Bandar Lampung","Taman Nasional Way Kambas",190,335},
{8,0,"Kepulauan Bangka Belitung","Pangkalpinang","Pantai Tanjung Tinggi",225,260},
{9,0,"Kepulauan Riau","Tanjungpinang","Pulau Penyengat",205,145},
{10,1,"DKI Jakarta","Jakarta","Kota Tua dan Monas",310,300},
{11,1,"Jawa Barat","Bandung","Gedung Sate dan Kawah Putih",295,330},
{12,1,"Jawa Tengah","Semarang","Candi Borobudur",365,345},
{13,1,"DI Yogyakarta","Yogyakarta","Keraton dan Candi Prambanan",390,365},
{14,1,"Jawa Timur","Surabaya","Tugu Pahlawan dan Gunung Bromo",435,375},
{15,1,"Banten","Serang","Taman Nasional Ujung Kulon",275,310},
{16,4,"Bali","Denpasar","Pura Besakih dan Tanah Lot",485,390},
{17,4,"Nusa Tenggara Barat","Mataram","Gunung Rinjani",530,400},
{18,4,"Nusa Tenggara Timur","Kupang","Taman Nasional Komodo",590,425},
{19,2,"Kalimantan Barat","Pontianak","Tugu Khatulistiwa",330,205},
{20,2,"Kalimantan Tengah","Palangka Raya","Taman Nasional Sebangau",390,240},
{21,2,"Kalimantan Selatan","Banjarbaru","Pasar Terapung Lok Baintan",430,285},
{22,2,"Kalimantan Timur","Samarinda","Kawasan IKN Nusantara",475,235},
{23,2,"Kalimantan Utara","Tanjung Selor","Hutan Lindung Sungai Sesayap",485,170},
{24,3,"Sulawesi Utara","Manado","Taman Laut Bunaken",570,185},
{25,3,"Sulawesi Tengah","Palu","Teluk Palu",565,260},
{26,3,"Sulawesi Selatan","Makassar","Benteng Rotterdam",555,335},
{27,3,"Sulawesi Tenggara","Kendari","Taman Nasional Wakatobi",605,335},
{28,3,"Gorontalo","Gorontalo","Benteng Otanaha",595,225},
{29,3,"Sulawesi Barat","Mamuju","Pantai Manakarra",530,300},
{30,5,"Maluku","Ambon","Benteng Belgica Banda Neira",690,280},
{31,5,"Maluku Utara","Sofifi","Kesultanan Ternate dan Tidore",680,205},
{32,6,"Papua","Jayapura","Danau Sentani",825,265},
{33,6,"Papua Barat","Manokwari","Pegunungan Arfak",765,315},
{34,6,"Papua Selatan","Merauke","Taman Nasional Wasur",850,390},
{35,6,"Papua Tengah","Nabire","Teluk Cenderawasih",800,345},
{36,6,"Papua Pegunungan","Wamena","Lembah Baliem",855,310},
{37,6,"Papua Barat Daya","Sorong","Raja Ampat",735,280}
};
static const char *s_regions[AETHER_ID_REGION_COUNT]={"Sumatra","Java","Kalimantan","Sulawesi","Bali and Nusa Tenggara","Maluku","Papua"};
void aether_indonesia_init(AetherIndonesiaState *s){if(!s)return;s->current_province=AETHER_ID_NO_PROVINCE;s->discovered_mask_low=0u;s->discovered_mask_high=0u;s->zone_generation=0u;}
u32 aether_indonesia_province_count(void){return AETHER_ID_PROVINCE_COUNT;}
const AetherIndonesiaProvince *aether_indonesia_province(u8 id){return id<AETHER_ID_PROVINCE_COUNT?&s_provinces[id]:0;}
const AetherIndonesiaProvince *aether_indonesia_find(const char *name){u8 i;if(!name||!name[0])return 0;for(i=0;i<AETHER_ID_PROVINCE_COUNT;i++)if(strcmp(name,s_provinces[i].province)==0)return &s_provinces[i];return 0;}
int aether_indonesia_enter(AetherIndonesiaState *s,u8 id){if(!s||id>=AETHER_ID_PROVINCE_COUNT)return 0;if(s->current_province!=id){s->current_province=id;if(id<32u)s->discovered_mask_low|=(1u<<id);else s->discovered_mask_high|=(1u<<(id-32u));s->zone_generation++;}return 1;}
int aether_indonesia_is_discovered(const AetherIndonesiaState *s,u8 id){if(!s||id>=AETHER_ID_PROVINCE_COUNT)return 0;return id<32u?((s->discovered_mask_low&(1u<<id))!=0u):((s->discovered_mask_high&(1u<<(id-32u)))!=0u);}
u32 aether_indonesia_discovered_count(const AetherIndonesiaState *s){u32 m,n=0;if(!s)return 0;m=s->discovered_mask_low;while(m){n+=m&1u;m>>=1;}m=s->discovered_mask_high;while(m){n+=m&1u;m>>=1;}return n;}
const char *aether_indonesia_region_name(u8 id){return id<AETHER_ID_REGION_COUNT?s_regions[id]:0;}
