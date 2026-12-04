#include "arcade_assets.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" const TextureSprite native_arcade_logo_defaults[21];
namespace turismo {
ArcadeMenuAssets::ArcadeMenuAssets(PrimitiveRenderer& renderer,const std::filesystem::path& data,unsigned language) {
    if(language>=6) throw std::invalid_argument("Unsupported Arcade language");
    Archive archive(read_file(data/"ARCADE.DAT"));
    // arcade_load_assets loads two distinct buffers. The original linker
    // places the second at +0x19c0, and menu descriptors reference both through
    // the first symbol. Keep that relationship explicit, never host adjacency.
    strings_=archive.extract((language+1)*2+0x5a);
    auto course=archive.extract((language+1)*2+0x59);
    if(strings_.size()!=5350 || course.size()!=2400) throw std::runtime_error("Unsupported Arcade localized data");
    strings_.resize(0x19c0+course.size());
    std::copy(course.begin(),course.end(),strings_.begin()+0x19c0);
    const unsigned offsets[]={0x667,0x678,0x689,0x1bc5,0x115c,0x1149};
    for(unsigned i=0;i<6;++i) quick_items_[i].data=const_cast<char*>(text(offsets[i]));
    quick={6,0,6,4,quick_items_.data(),0,22,4,1,0,0,0};
    difficulty={3,1,3,8,level_items_.data(),0,25,8,0,0,0,0};
    renderer.upload_tim(archive.extract(0x2f),768|(255<<16),768);
    renderer.upload_tim(archive.extract(0x56),896|(496<<16),832|(256<<16));
    renderer.upload_tim(archive.extract(0x4a),960|(496<<16),960|(256<<16));
    renderer.upload_tim(archive.extract(0x49),576|(496<<16),576|(256<<16));
    std::copy_n(native_arcade_logo_defaults,21,logos.begin());
    if(language==0) logos[1]=logos[11];
    const unsigned maker_map[]={0,1,2,3,4,5,6,7,10,9};
    for(unsigned i=0;i<10;++i) maker_items_[i]={2,0,&logos[maker_map[i]]};
    makers={10,0,6,127,maker_items_.data(),0,22,2,0,0,0,0};
    for(unsigned i=0;i<3;++i) {
        unsigned cx=896+i*16,cy=506,ty=i*25;
        auto tim=archive.extract((language+1)*3+0x30+i);
        auto image=decode_tim(tim);
        if(image.width!=208 || image.height!=25) throw std::runtime_error("Unexpected Arcade difficulty image");
        renderer.upload_tim(tim,cx|(cy<<16),960|(ty<<16));
        level_sprites_[i]={15,0,(ty<<8)|(((cx>>4)|(cy<<6))<<16),208,25,(25<<16)|208};
        level_items_[i]={2,0,&level_sprites_[i]};
    }
}
const char* ArcadeMenuAssets::text(std::size_t offset) const {
    if(offset>=strings_.size() || std::find(strings_.begin()+offset,strings_.end(),0)==strings_.end())
        throw std::runtime_error("Invalid Arcade text offset");
    return reinterpret_cast<const char*>(strings_.data()+offset);
}
}
