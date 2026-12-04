#include "car_database.hpp"
#include "system_data.hpp"
#include <algorithm>
#include <charconv>
#include <functional>
#include <stdexcept>
namespace turismo {
namespace {
#include "generated/native/gtmain_part_commands.hpp"
void need(bool valid){if(!valid)throw std::runtime_error("Invalid CARINF database");}
unsigned word(std::span<const std::uint8_t> b,std::size_t p){need(p<=b.size() && b.size()-p>=2);return b[p]|(unsigned(b[p+1])<<8);}
unsigned dword(std::span<const std::uint8_t> b,std::size_t p){return word(b,p)|(word(b,p+2)<<16);}
Bytes load(const std::filesystem::path& data) {
    const SystemData system(data);
    auto it=system.environment.find("carinf.file");need(it!=system.environment.end());
    auto comma=it->second.find(',');need(comma!=std::string::npos);
    auto text=std::string_view(it->second).substr(comma+1);unsigned size=0;
    auto result=std::from_chars(text.data(),text.data()+text.size(),size);
    need(result.ec==std::errc{} && result.ptr==text.data()+text.size() && size>0);
    return decompress_lz(read_file(data/"CARINF.DAT"),size);
}
struct Part {unsigned type,table;const unsigned* commands;};
const Part parts[]={
    {2,13,nullptr},{1,14,k_gtmain_part_cmd_body_spec},{3,15,nullptr},
    {1,16,k_gtmain_part_cmd_brakes},{4,17,nullptr},{1,18,k_gtmain_part_cmd_clutch},
    {1,19,nullptr},{1,20,nullptr},{1,21,nullptr},{1,22,k_gtmain_part_cmd_flywheel},
    {5,23,k_gtmain_part_cmd_gearbox},{1,24,nullptr},{1,25,k_gtmain_part_cmd_lightweight},
    {6,26,nullptr},{7,27,nullptr},{1,28,nullptr},{1,29,k_gtmain_part_cmd_driveshaft},
    {8,30,k_gtmain_part_cmd_racing_mod},{9,31,nullptr},{10,32,nullptr},
    {11,33,k_gtmain_part_cmd_suspension},{1,34,k_gtmain_part_cmd_tires},{12,35,nullptr}};
}
CarDatabase::CarDatabase(const std::filesystem::path& data):CarDatabase(load(data)){}
CarDatabase::CarDatabase(Bytes expanded) {
    Archive archive(std::move(expanded));need(archive.entries().size()==tables_.size());
    for(unsigned i=0;i<tables_.size();++i){
        tables_[i]=archive.extract(i);auto& b=tables_[i];need(b.size()>=24);
        auto count=word(b,14),stride=dword(b,20);
        need(stride>0 && count<=(b.size()-24)/stride);
    }
    need(dword(tables_[13],20)==424);
    for(unsigned i=0;i<13;++i)need(dword(tables_[i],20)==108);
}
unsigned CarDatabase::row_count(unsigned table) const {need(table<tables_.size());return word(tables_[table],14);}
std::span<const std::uint8_t> CarDatabase::row(unsigned table,unsigned id) const {
    need(table<tables_.size() && id>0 && id<=row_count(table));
    auto& b=tables_[table];auto stride=dword(b,20);
    return std::span(b).subspan(24+std::size_t(id-1)*stride,stride);
}
CarSettings CarDatabase::settings(std::string_view code,unsigned group) const {
    need(group<13 && code.size()==5);
    auto find=[&](std::string_view name,bool flag)->unsigned {
        for(unsigned id=1;id<=row_count(group);++id){
            auto record=row(group,id);auto base=word(record,0);if(!base)continue;
            auto spec=row(13,base);auto end=std::find(spec.begin(),spec.begin()+6,0);
            need(end!=spec.begin()+6);
            std::string_view candidate(reinterpret_cast<const char*>(spec.data()),std::size_t(end-spec.begin()));
            if(candidate==name && (!flag || word(record,34)))return id;
        }
        return 0;
    };
    auto id=find(code,false);
    if(!id && code[4]=='r'){std::string normal(code);normal[4]='n';id=find(normal,true);}
    // The original defaults to the first group record for missing entries.
    auto record=row(group,id?id:1);CarSettings out{};std::copy_n(record.begin(),out.size(),out.begin());return out;
}
std::string_view CarDatabase::text(unsigned table,unsigned key)const{
    need(table<tables_.size());const auto& b=tables_[table];
    std::size_t at=24+std::size_t(row_count(table))*dword(b,20);
    auto groups=dword(b,at);auto group=key>>16,index=key&65535;
    need(group<groups && groups<=(b.size()-at-4)/4);at+=4+groups*4;
    // Serialized pointer slots are placeholders. Walk the packed groups as
    // init_string_table_ptrs does, without installing PS1 or host addresses.
    for(unsigned g=0;g<=group;++g){auto count=word(b,at);at+=2;
        if(g==group)need(index<count);
        for(unsigned i=0;i<count;++i){need(at<b.size());auto length=b[at++];need(length<b.size()-at && b[at+length]==0);
            if(g==group && i==index)return {reinterpret_cast<const char*>(b.data()+at),length};
            at+=length+1;
        }
        at=(at+1)&~std::size_t(1);
    }
    throw std::runtime_error("Missing CARINF string");
}
std::string_view CarDatabase::model_name(const CarSettings& car)const{
    auto base=row(13,word(car,0)&4095);return text(13,dword(base,392));
}
std::string CarDatabase::full_name(const CarSettings& car)const{
    auto base=row(13,word(car,0)&4095);std::string name(text(13,dword(base,392)));auto suffix=text(13,dword(base,396));
    if(suffix.empty() || suffix.front()!='-'){name+=' ';name+=suffix;}return name;
}
std::string_view CarDatabase::color_name(unsigned base_id,char color_code)const{
    need(base_id>0 && base_id<=row_count(13));
    auto key=static_cast<unsigned char>(color_code)|0x20;
    for(unsigned id=1;id<=row_count(38);++id){auto entry=row(38,id);
        if(word(entry,0)!=base_id)continue;
        need(entry.size()>=84);
        for(unsigned i=0;i<16;++i)if(entry[2+i]==key)return text(38,dword(entry,20+i*4));
        break;
    }
    return {};
}
CarSpecification CarDatabase::specification(const CarSettings& settings) const {
    CarSpecification out{};need((word(settings,0)&4095)!=0);
    std::array<unsigned,17> torque{};
    for(unsigned i=0;i<torque.size();++i)torque[i]=dword(std::span(k_gtmain_part_cmd_torque_curve),i*4);
    std::function<void(std::span<const std::uint8_t>,const unsigned*,unsigned)> apply;
    apply=[&](std::span<const std::uint8_t> input,const unsigned* commands,unsigned depth){
        need(depth<2);
        for(;*commands;++commands){
            unsigned cmd=*commands,dst=cmd&1023,src=(cmd>>10)&1023,type=(cmd>>20)&15;
            if((cmd>>24)==1){
                if(type==9 || type==10){auto id=word(input,src);apply(row(type==9?36:37,id),type==9?k_gtmain_part_cmd_tire_compound:k_gtmain_part_cmd_tire_load,depth+1);continue;}
                constexpr unsigned lengths[]={1,2,4,6,0,12,13,17,19};need(type<9);auto n=lengths[type];
                need(dst<=out.size() && n<=out.size()-dst && src<=input.size() && n<=input.size()-src);
                std::copy_n(input.begin()+src,n,out.begin()+dst);
            } else {
                need(src<input.size() && dst<out.size());
                auto value=(type==0?unsigned(out[dst]):word(out,dst))*input[src]/100;
                out[dst]=std::uint8_t(value);if(type)out[dst+1]=std::uint8_t(value>>8);
            }
        }
    };
    for(unsigned i=0;i<std::size(parts);++i){
        auto part=parts[i];auto id=word(settings,i*2);if(!id)continue;if(part.type==2)id&=4095;
        auto data=row(part.table,id);auto commands=part.commands?part.commands:torque.data();
        switch(part.type){
        case 2:need(data.size()>=out.size());std::copy_n(data.begin(),out.size(),out.begin());continue;
        case 3:case 7:
            need(data.size()>18);for(unsigned n=52;n<68;++n)out[n]+=data[18];out[50]+=data[18];out[49]+=data[18];break;
        case 4:out[46]=settings[64];out[47]=settings[77];continue;
        case 5:std::copy_n(settings.begin()+46,16,out.begin()+26);break;
        case 6:need(data.size()>=22);out[384]=data[20];out[385]=data[21];break;
        case 8:out[136]=settings[65];out[137]=settings[78];break;
        case 9:out[111]=settings[66];continue;
        case 10:out[123]=settings[79];continue;
        case 11:{
            constexpr unsigned dst[]={278,108,110,115,119,117,121,279,109,122,127,131,129,133};
            constexpr unsigned src[]={68,67,69,70,71,72,73,81,80,82,83,84,85,86};
            for(unsigned n=0;n<std::size(dst);++n)out[dst[n]]=settings[src[n]];break;
        }
        case 12:out[45]=settings[63];apply(data,k_gtmain_part_cmd_turbo_boost,0);break;
        }
        apply(data,commands,0);
    }
    return out;
}
}
