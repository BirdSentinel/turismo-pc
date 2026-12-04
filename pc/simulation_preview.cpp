#include "simulation_preview.hpp"
#include "simulation_resources.hpp"
#include <stdexcept>
namespace turismo {
SimulationPreview::SimulationPreview(const std::filesystem::path& data,const SystemData& system,const CarDatabase& database):system_(system),database_(database),cars_(data,system){
    auto icons=SimulationResources(data).image_bytes("system.tim");
    auto word=[&](std::size_t at){if(at>icons.size() || icons.size()-at<4)throw std::invalid_argument("Truncated preview environment TIM");unsigned v=0;for(unsigned i=0;i<4;++i)v|=unsigned(icons[at+i])<<(i*8);return v;};
    // US menu_icons.c index 22: original 128x128 environment map.
    std::size_t at=0;
    for(unsigned i=0;i<=22;++i){
        if(word(at)!=16 || word(at+4)!=8)throw std::invalid_argument("Invalid preview environment TIM");
        auto palette=word(at+8);if(palette<12 || palette>icons.size()-at-8)throw std::invalid_argument("Invalid environment palette");
        auto pixels=word(at+8+palette);auto size=std::uint64_t(8)+palette+pixels;
        if(pixels<12 || size>icons.size()-at)throw std::invalid_argument("Invalid environment pixels");
        if(i==22)environment_=Bytes(icons.begin()+at,icons.begin()+at+size);
        at+=size;
    }
    auto image=decode_tim(environment_);if(image.width!=128 || image.height!=128)throw std::invalid_argument("Invalid environment dimensions");
}
void SimulationPreview::load(const CarSettings& settings){
    auto base=database_.row(13,(settings[0]|(unsigned(settings[1])<<8))&4095);
    std::string code(reinterpret_cast<const char*>(base.data()),5);
    if(settings[34]|settings[35])code[4]='r';
    auto id=system_.car_index(code);unsigned color=settings[1]>>4;
    if(id!=id_){auto next=cars_.load(id,0);if(color>=next.texture.palettes.size())throw std::invalid_argument("Preview paint outside model palettes");asset_=std::move(next);id_=id;yaw_=-100;}
    if(color>=asset_->texture.palettes.size())throw std::invalid_argument("Preview paint outside model palettes");
    color_=color;
    dirt_=settings[90]|(unsigned(settings[91])<<8);
}
ShowroomStats SimulationPreview::draw(PrimitiveRenderer& renderer,bool info,bool racing_shop,bool selling,bool washing,int spin){
    if(!asset_)return {};
    // Original load_car: page 30 and first CLUT 0x782c. These lie outside
    // the 640x480 display and do not overlap the native font or menu icons.
    asset_->texture.upload_color(renderer,30,0x782c,color_);
    renderer.upload_tim(environment_,640|(485<<16),960|(256<<16));
    yaw_=(yaw_+spin)&4095;
    ShowroomOptions options;options.yaw=yaw_;
    options.viewport_x=150;options.viewport_y=55;options.viewport_width=458;options.viewport_height=242;options.frustum_margin=16;
    options.focal=900;options.texture_page=30;options.clut=0x782c;
    options.clear=false;options.reflection=false;options.environment=true;options.floor_scale=2867;
    options.environment_page=0x3f;options.environment_clut=0x7968;options.environment_fade=dirt_;
    if(info){options.viewport_x=50;options.viewport_y=32;options.viewport_width=589;options.viewport_height=190;options.pitch=-10;}
    if(racing_shop){options.viewport_x=186;options.viewport_width=421;}
    // Original car_preview_set_viewport stores x/y/width/height, including
    // the rectangles passed by used_sell_event and carwash_draw.
    if(selling){options.viewport_x=150;options.viewport_y=65;options.viewport_width=458;options.viewport_height=252;}
    if(washing){options.viewport_x=50;options.viewport_y=70;options.viewport_width=421;options.viewport_height=366;}
    options.center_x=options.viewport_x+options.viewport_width/2;options.center_y=options.viewport_y+options.viewport_height/2;
    const unsigned top=0xe3000000u|unsigned(options.viewport_x)|(unsigned(options.viewport_y)<<10);
    const unsigned bottom=0xe4000000u|unsigned(options.viewport_x+options.viewport_width-1)|(unsigned(options.viewport_y+options.viewport_height-1)<<10);
    renderer.submit({&top,1});renderer.submit({&bottom,1});
    auto result=draw_showroom(renderer,asset_->model,options);
    const unsigned restore_top=0xe3000000u,restore_bottom=0xe4000000u|639|(479<<10);
    renderer.submit({&restore_top,1});renderer.submit({&restore_bottom,1});return result;
}
}
