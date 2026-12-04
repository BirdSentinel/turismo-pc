#include "course_assets.hpp"
#include <stdexcept>
namespace turismo {
CourseAssets::CourseAssets(PrimitiveRenderer& renderer,ArcadeMenuAssets& menu,const std::filesystem::path& data)
    :archive_(read_file(data/"ARCADE.DAT")) {
    static_assert(sizeof(CourseItem)==12);
    constexpr unsigned offsets[]={0x1d0f,0x1d2b,0x1c6e,0x1cd7,0x1c9e,0x1d1f,0x1cc1,0x1c61};
    for(unsigned i=0;i<8;++i) {
        items[i]={2,&menu.logos[13+i],menu.text(offsets[i])};
        titles[i]=menu.text(0x19c0+i*9);
        unsigned col=i&3,cx=896+col*16,cy=504+(i>>2),tx=704+col*32,ty=256+(i>>2)*88;
        auto tim=archive_.extract(0x4b+i);auto image=decode_tim(tim);
        if(image.width!=120 || image.height!=88)throw std::runtime_error("Course thumbnail dimensions");
        renderer.upload_tim(tim,cx|(cy<<16),tx|(ty<<16));
        thumbnails[i]={static_cast<short>(27+(col>>1)),0,((tx*4)&255)|((ty&255)<<8)|(((cx>>4)|(cy<<6))<<16),120,88,(88<<16)|120};
    }
    constexpr unsigned high_offsets[]={0x1cd7,0x1cc1,0x1caa},xs[]={864,864,832},ys[]={256,344,384};
    for(unsigned i=0;i<3;++i) {
        hifi_items[i]={2,&menu.logos[13+i],menu.text(high_offsets[i])};hifi_titles[i]=menu.text(0x1a08+i*9);
        auto tim=archive_.extract(0x53+i);auto image=decode_tim(tim);
        if(image.width!=120 || image.height!=88)throw std::runtime_error("Hi-Fi thumbnail dimensions");
        renderer.upload_tim(tim,928|((432+i)<<16),xs[i]|(ys[i]<<16));
        hifi_thumbnails[i]={29,0,((xs[i]*4)&255)|((ys[i]&255)<<8)|((0x6c3a+i*64)<<16),120,88,(88<<16)|120};
    }
    hifi={3,0,256,16,0,reinterpret_cast<char*>(hifi_items.data()),0,0,0,0};
    normal={8,0,256,16,0,reinterpret_cast<char*>(items.data()),0,0,0,0};
}
TextureSprite CourseAssets::load_preview(PrimitiveRenderer& renderer,unsigned course,bool hifi) {
    if(course>=(hifi?3u:8u))throw std::out_of_range("Course preview index");
    unsigned slot=course&1,cx=896+slot*16,cy=503,ty=256+slot*80;
    auto tim=archive_.extract((hifi?44:36)+course);auto image=decode_tim(tim);
    if(image.width!=160 || image.height!=80)throw std::runtime_error("Course preview dimensions");
    renderer.upload_tim(tim,cx|(cy<<16),640|(ty<<16));
    return {26,0,(slot*80<<8)|(((cx>>4)|(cy<<6))<<16),160,80,(80<<16)|160};
}
}

