#include "car_database.hpp"
#include "system_data.hpp"
#include <algorithm>
#include <cstring>
#include <iostream>
#include <stdexcept>
extern "C" {
#include "../../src/GTMENU/car_db.h"
void init_carinf_subtable(void*);
char* format_car_name(unsigned short*,char*);
int get_car_color_name(int,char,void*);
CarDb* reference_db;
CarDb* car_db_get_table(int table){return table==13?reference_db:nullptr;}
char* crt_strcpy(char* dst,const char* src){return std::strcpy(dst,src);}
char* crt_strcat(char* dst,const char* src){return std::strcat(dst,src);}
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");std::filesystem::path data(argv[1]);SystemData system(data);auto file=system.environment.at("carinf.file");auto size=std::stoul(file.substr(file.find(',')+1));
    auto expanded=decompress_lz(read_file(data/"CARINF.DAT"),size);CarDatabase db(expanded);Archive archive(expanded);auto table=archive.extract(13);
    init_carinf_subtable(table.data());reference_db=reinterpret_cast<CarDb*>(table.data());unsigned checked=0;
    for(unsigned id=1;id<=db.row_count(13);++id){CarSettings car{};car[0]=id&255;car[1]=(id>>8)|0xb0;
        unsigned short unpacked=static_cast<unsigned short>((id-1)|0xb000);char expected[1024]{};format_car_name(&unpacked,expected);
        check(db.full_name(car)==expected,"Name differs from original formatter");
        auto key=reference_db->entries[id-1].model_name;
        auto model=reinterpret_cast<char*>(string_table_nth(reference_db->names->tab[key>>16],key&65535))+1;
        check(db.model_name(car)==model,"Model name differs from original lookup");++checked;
    }
    auto color_reference=expanded;init_carinf_subtable(color_reference.data()+archive.entries()[38].offset);unsigned colors_checked=0;
    for(unsigned id=1;id<=db.row_count(13);++id)for(unsigned code=0;code<128;++code){
        auto expected=reinterpret_cast<const char*>(get_car_color_name(id,char(code),color_reference.data()));
        check(db.color_name(id,char(code))==(expected?std::string_view(expected):std::string_view{}),"Color name differs from original lookup");++colors_checked;
    }
    bool failed=false;try{db.text(13,0xffff0000u);}catch(const std::exception&){failed=true;}check(failed,"Invalid string group accepted");
    failed=false;try{db.text(13,65535);}catch(const std::exception&){failed=true;}check(failed,"Invalid string index accepted");
    failed=false;try{db.model_name(CarSettings{});}catch(const std::exception&){failed=true;}check(failed,"Zero car ID accepted");
    auto key=reference_db->entries[0].model_name;
    auto record=string_table_nth(reference_db->names->tab[key>>16],key&65535);
    auto offset=archive.entries()[13].offset+std::size_t(record-table.data());
    auto corrupt=expanded;corrupt[offset+1+record[0]]=1;CarDatabase malformed(corrupt);CarSettings first{};first[0]=1;
    failed=false;try{malformed.model_name(first);}catch(const std::exception&){failed=true;}check(failed,"Unterminated car name accepted");
    std::cout<<"PASS: "<<checked<<" model/full names match original CARINF pointer initialization and garage name formatter, packed colors and invalid keys\n";
    std::cout<<"PASS: "<<colors_checked<<" color-name lookups match original C, including case folding and missing codes\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
