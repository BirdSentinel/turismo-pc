#include "memory_card.hpp"
#include "save_game.hpp"
#include <algorithm>
#include <cstring>
#include <fstream>
#include <stdexcept>
namespace turismo {
namespace {
// Directory frame states (PSX BIOS): first/middle/last block of a file, free.
constexpr std::uint8_t state_first=0x51,state_middle=0x52,state_last=0x53,state_free=0xa0;
constexpr unsigned name_offset=10,name_length=21,blocks=15;
std::uint32_t get32(const std::uint8_t* p){return p[0]|(p[1]<<8)|(p[2]<<16)|(std::uint32_t(p[3])<<24);}
void put32(std::uint8_t* p,std::uint32_t v){for(unsigned i=0;i<4;++i)p[i]=std::uint8_t(v>>(8*i));}
std::uint16_t get16(const std::uint8_t* p){return std::uint16_t(p[0]|(p[1]<<8));}
void put16(std::uint8_t* p,std::uint16_t v){p[0]=std::uint8_t(v);p[1]=std::uint8_t(v>>8);}
std::string entry_name(const std::uint8_t* p){
    std::string name(reinterpret_cast<const char*>(p+name_offset),name_length);
    return name.substr(0,name.find('\0'));
}
}
VirtualMemoryCard::VirtualMemoryCard(std::filesystem::path image):path_(std::move(image)){
    std::error_code error;
    if(std::filesystem::exists(path_,error)){
        std::ifstream file(path_,std::ios::binary|std::ios::ate);
        // Emulator images with a 3904-byte DexDrive header are not supported;
        // anything but a raw 128 KiB image reads as an unformatted card.
        if(file && file.tellg()==std::streamoff(image_size)){file.seekg(0);file.read(reinterpret_cast<char*>(image_.data()),image_size);}
    }else{format();}
}
bool VirtualMemoryCard::formatted()const{return image_[0]=='M' && image_[1]=='C';}
void VirtualMemoryCard::seal(unsigned sector){
    auto* p=frame(sector);std::uint8_t x=0;for(unsigned i=0;i<frame_size-1;++i)x^=p[i];p[frame_size-1]=x;
}
void VirtualMemoryCard::format(){
    image_.fill(0);
    frame(0)[0]='M';frame(0)[1]='C';seal(0);
    for(unsigned i=1;i<=blocks;++i){auto* p=frame(i);p[0]=state_free;put16(p+8,0xffff);seal(i);}
    // Broken-sector list: no replacements.
    for(unsigned i=16;i<36;++i){auto* p=frame(i);put32(p,0xffffffffu);put16(p+8,0xffff);seal(i);}
    std::memcpy(frame(63),frame(0),frame_size);
    commit();
}
std::vector<unsigned> VirtualMemoryCard::chain(unsigned first)const{
    std::vector<unsigned> result;
    for(unsigned block=first;block<blocks && result.size()<blocks;){
        result.push_back(block);auto next=get16(frame(1+block)+8);
        if(next==0xffff)break;block=next;
    }
    return result;
}
std::vector<VirtualMemoryCard::File> VirtualMemoryCard::files()const{
    std::vector<File> result;if(!formatted())return result;
    for(unsigned i=0;i<blocks;++i){auto* p=frame(1+i);
        if(p[0]==state_first)result.push_back({entry_name(p),get32(p+4),i});}
    return result;
}
std::optional<VirtualMemoryCard::File> VirtualMemoryCard::find(std::string_view name)const{
    for(auto& file:files())if(file.name==name)return file;
    return std::nullopt;
}
unsigned VirtualMemoryCard::free_blocks()const{
    if(!formatted())return 0;unsigned free=0;
    for(unsigned i=0;i<blocks;++i)if((frame(1+i)[0]&0xf0)==state_free)++free;
    return free;
}
bool VirtualMemoryCard::create(std::string_view name,unsigned count){
    if(!formatted() || name.empty() || name.size()>=name_length || !count || count>blocks || find(name))return false;
    std::vector<unsigned> chosen;
    for(unsigned i=0;i<blocks && chosen.size()<count;++i)if((frame(1+i)[0]&0xf0)==state_free)chosen.push_back(i);
    if(chosen.size()<count)return false;
    for(std::size_t i=0;i<chosen.size();++i){
        auto* p=frame(1+chosen[i]);std::memset(p,0,frame_size);
        p[0]=i==0?state_first:i+1==chosen.size()?state_last:state_middle;
        if(i==0){put32(p+4,count*block_size);std::memcpy(p+name_offset,name.data(),name.size());}
        put16(p+8,i+1<chosen.size()?std::uint16_t(chosen[i+1]):0xffff);seal(1+chosen[i]);
        std::fill_n(image_.begin()+(1+chosen[i])*block_size,block_size,0);
    }
    commit();return true;
}
bool VirtualMemoryCard::erase(std::string_view name){
    auto file=find(name);if(!file)return false;
    for(auto block:chain(file->first_block)){auto* p=frame(1+block);
        // The BIOS only marks the entries deleted (0xa1..0xa3); data stays.
        p[0]=std::uint8_t(state_free|(p[0]&0x0f));seal(1+block);}
    commit();return true;
}
bool VirtualMemoryCard::read(std::string_view name,std::size_t offset,std::span<std::uint8_t> out)const{
    auto file=find(name);if(!file || offset+out.size()>file->size)return false;
    auto list=chain(file->first_block);
    for(std::size_t done=0;done<out.size();){
        auto at=offset+done,block=at/block_size,inside=at%block_size;
        if(block>=list.size())return false;
        auto n=std::min(out.size()-done,block_size-inside);
        std::copy_n(image_.begin()+(1+list[block])*block_size+inside,n,out.begin()+done);done+=n;
    }
    return true;
}
bool VirtualMemoryCard::write(std::string_view name,std::size_t offset,std::span<const std::uint8_t> data){
    auto file=find(name);if(!file || offset+data.size()>file->size)return false;
    auto list=chain(file->first_block);
    for(std::size_t done=0;done<data.size();){
        auto at=offset+done,block=at/block_size,inside=at%block_size;
        if(block>=list.size())return false;
        auto n=std::min(data.size()-done,block_size-inside);
        std::copy_n(data.begin()+done,n,image_.begin()+(1+list[block])*block_size+inside);done+=n;
    }
    commit();return true;
}
bool VirtualMemoryCard::read_frame(unsigned sector,std::span<std::uint8_t,frame_size> out)const{
    if(sector>=image_size/frame_size)return false;std::copy_n(frame(sector),frame_size,out.begin());return true;
}
bool VirtualMemoryCard::write_frame(unsigned sector,std::span<const std::uint8_t,frame_size> data){
    if(sector>=image_size/frame_size)return false;std::copy(data.begin(),data.end(),frame(sector));commit();return true;
}
void VirtualMemoryCard::commit(){write_file_atomically(path_,image_);}
MemoryCardSlots::MemoryCardSlots(std::filesystem::path saves,std::filesystem::path game_save):saves_(std::move(saves)),game_save_(std::move(game_save)){}
VirtualMemoryCard& MemoryCardSlots::slot(unsigned index){
    if(index>1)throw std::invalid_argument("Memory card slot must be 0 or 1");
    if(!cards_[index])cards_[index].emplace(saves_/("memcard"+std::to_string(index+1)+".mcd"));
    return *cards_[index];
}
}
