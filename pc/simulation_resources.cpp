#include "simulation_resources.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
namespace turismo {
namespace {
std::string folded(std::string_view text){std::string result(text);for(auto& c:result)if(c>='A' && c<='Z')c+=32;return result;}
struct Reader {
    std::span<const std::uint8_t> bytes;std::size_t offset=16;
    unsigned byte(){if(offset>=bytes.size())throw std::invalid_argument("Truncated GTHTML page");return bytes[offset++];}
    unsigned word(){auto lo=byte();return lo|(byte()<<8);}
    unsigned color(){auto lo=word();return lo|(byte()<<16);}
    std::string string(){auto length=byte();if(length&128)length=((length&127)<<8)|byte();
        if(length>bytes.size()-offset)throw std::invalid_argument("Truncated GTHTML string");
        std::string result(reinterpret_cast<const char*>(bytes.data()+offset),length);offset+=length;return result;}
};
std::vector<std::string> names(std::span<const std::uint8_t> bytes){
    std::vector<std::string> result;std::size_t start=0;
    for(std::size_t i=0;i<bytes.size();++i){if(bytes[i]==0)break;if(bytes[i]!='\n')continue;
        if(i==start)return result;
        auto name=folded(std::string_view(reinterpret_cast<const char*>(bytes.data()+start),i-start));
        if(std::find(result.begin(),result.end(),name)!=result.end())throw std::invalid_argument("Duplicate menu resource name");
        result.push_back(std::move(name));start=i+1;}
    throw std::invalid_argument("Unterminated menu name catalog");
}
}
SimulationPage parse_simulation_page(std::span<const std::uint8_t> bytes){
    if(bytes.size()<17 || std::memcmp(bytes.data(),"@(#)GTHTML",10)!=0)throw std::invalid_argument("Invalid GTHTML header");
    Reader reader{bytes};SimulationPage page;std::string group;
    for(unsigned tag;(tag=reader.byte())!=0;){
        switch(tag){
        case 0x8d:break;
        case 0xaf:group.clear();break;
        case 0x0d:{auto flags=reader.byte();if(flags&~63u)throw std::invalid_argument("Unknown GTHTML body attributes");
            for(unsigned bit=0;bit<6;++bit)if(flags&(1u<<bit)){
                if(bit==1)page.background=reader.string();else{page.colors[bit]=reader.color();page.color_mask|=1u<<bit;}}
            break;}
        case 0x2f:group=reader.string();break;
        case 5:{SimulationArea area;area.group=group;area.shape=reader.byte();auto count=reader.word();
            if(area.shape==1 && count==4){for(auto& v:area.coordinates)v=static_cast<std::int16_t>(reader.word());}
            else if(area.shape==2 && count==3){area.coordinates[2]=static_cast<std::int16_t>(reader.word());area.coordinates[3]=static_cast<std::int16_t>(reader.word());area.coordinates[0]=static_cast<std::int16_t>(reader.word());}
            else throw std::invalid_argument("Unknown GTHTML area shape");
            area.target=reader.string();if(area.target.starts_with("BP"))page.back=area.target.substr(3);else page.areas.push_back(std::move(area));break;}
        default:throw std::invalid_argument("Unsupported GTHTML tag "+std::to_string(tag)+" at "+std::to_string(reader.offset-1));
        }
    }
    return page;
}
SimulationResources::SimulationResources(const std::filesystem::path& data):pages_([&]{
    Archive raw(read_file(data/"MENU_RAW.ARC"));names_=turismo::names(raw.extract(0));return raw.extract(5);
}()),data_(data){
    if(names_.size()!=pages_.entries().size())throw std::invalid_argument("Menu page catalog/archive count mismatch");
    image_names_=turismo::names(Archive(read_file(data/"MENU_RAW.ARC")).extract(1));
    sequence_names_=turismo::names(Archive(read_file(data/"MENU_RAW.ARC")).extract(2));
}
Bytes SimulationResources::sequence_bytes(std::string_view name){
    auto key=folded(name);auto it=std::find(sequence_names_.begin(),sequence_names_.end(),key);
    if(it==sequence_names_.end())throw std::out_of_range("Unknown menu sequence: "+std::string(name));
    if(!sequences_){sequences_.emplace(Archive(read_file(data_/"MENU_RAW.ARC")).extract(3));
        if(sequences_->entries().size()!=sequence_names_.size())throw std::invalid_argument("Menu sequence catalog/archive count mismatch");}
    return sequences_->extract(it-sequence_names_.begin());
}
Bytes SimulationResources::page_bytes(std::string_view name)const{
    auto key=folded(name);auto it=std::find(names_.begin(),names_.end(),key);
    if(it==names_.end())throw std::out_of_range("Unknown menu page: "+std::string(name));return pages_.extract(it-names_.begin());
}
SimulationPage SimulationResources::page(std::string_view name)const{return parse_simulation_page(page_bytes(name));}
Bytes SimulationResources::image_bytes(std::string_view name,unsigned bank){
    auto key=folded(name);auto it=std::find(image_names_.begin(),image_names_.end(),key);
    if(it==image_names_.end())throw std::out_of_range("Unknown menu image: "+std::string(name));
    if(image_bank_!=bank){Archive archive(read_file(data_/"MENU_IMG.ARC"));Archive selected(archive.extract(bank));
        if(selected.entries().size()!=image_names_.size())throw std::invalid_argument("Menu image catalog/archive count mismatch");
        images_=std::move(selected);image_bank_=bank;}
    return images_->extract(it-image_names_.begin());
}
bool SimulationResources::has_image(std::string_view name)const{
    auto key=folded(name);return std::find(image_names_.begin(),image_names_.end(),key)!=image_names_.end();
}
Image SimulationResources::background(std::string_view name,unsigned bank){
    Archive tiles(image_bytes(name,bank));if(tiles.entries().size()!=7)throw std::invalid_argument("Invalid SLT background tile count");
    auto clut=tiles.extract(0);if(clut.size()!=32)throw std::invalid_argument("Invalid SLT background palette");
    std::array<std::uint32_t,16> colors;auto expand=[](unsigned value){return (value<<3)|(value>>2);};
    for(unsigned i=0;i<16;++i){unsigned color=clut[i*2]|(unsigned(clut[i*2+1])<<8);
        colors[i]=0xff000000u|(expand(color&31)<<16)|(expand((color>>5)&31)<<8)|expand((color>>10)&31);}
    Image result{640,480,std::vector<std::uint32_t>(640*480)};
    // Original gtmenu_fonts.s: six interleaved X/Y and word-width/height pairs.
    constexpr unsigned xs[]={0,256,512,0,256,512},ys[]={0,0,0,256,256,256};
    constexpr unsigned widths[]={256,256,128,256,256,128},heights[]={256,256,256,224,224,224};
    for(unsigned tile=0;tile<6;++tile){auto pixels=tiles.extract(tile+1);auto width=widths[tile],height=heights[tile];
        if(pixels.size()!=width*height/2)throw std::invalid_argument("Invalid SLT background tile dimensions");
        for(unsigned y=0;y<height;++y)for(unsigned x=0;x<width;++x){auto byte=pixels[(y*width+x)/2];
            result.pixels[(ys[tile]+y)*640+xs[tile]+x]=colors[(byte>>((x&1)*4))&15];}}
    return result;
}
}
