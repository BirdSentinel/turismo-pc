#include "simulation_trade_screen.hpp"
#include "simulation_trade.hpp"
#include "simulation_resources.hpp"
#include "simulation_font.hpp"
#include "simulation_audio.hpp"
#include "sequence_player.hpp"
#include "memory_card.hpp"
#include "save_game.hpp"
#include <atomic>
#include <memory>
#include <algorithm>
namespace turismo {
namespace {
struct PickResult {std::atomic<bool> done=false;std::string path;bool error=false;};
void SDLCALL picked(void* userdata,const char* const* files,int){
    std::unique_ptr<std::shared_ptr<PickResult>> owner(static_cast<std::shared_ptr<PickResult>*>(userdata));
    auto& result=**owner;
    try {result.error=!files;if(files && files[0])result.path=files[0];}catch(...){result.error=true;}
    result.done.store(true,std::memory_order_release);
}
constexpr const char* pages[]={"trade.htm","trade.htm","trade-loading.htm","trade-info.htm","trade-buy-conf.htm","trade-buy.htm","trade-money.htm","trade-full.htm","trade-nocard.htm","trade-cardbreak.htm","trade-unformat.htm","trade-error.htm","trade-incorrectdata.htm","trade-nodata.htm","trade-nocar.htm"};
}
TradeScreenAction run_simulation_trade_screen(Platform& platform,const std::filesystem::path& data,SimulationState& game,const TradeScreenOptions& options){
    SimulationResources resources(data);CarDatabase db(data);PrimitiveRenderer gpu;SimulationFont font(gpu);
    std::optional<SimulationAudio> own_audio;
    if(!options.audio){own_audio.emplace(InstrumentSoundBank(resources.image_bytes("gt.ins")));own_audio->observe_play=options.observe_effect;platform.clear_effects();}
    auto& audio=options.audio?*options.audio:*own_audio;
    if(!options.music)platform.clear_music();
    struct Cleanup{Platform& p;bool shared_music,shared_effects;~Cleanup(){if(!shared_effects)p.clear_effects();if(!shared_music)p.clear_music();}} cleanup{platform,options.music!=nullptr,options.audio!=nullptr};
    unsigned page=0,choice=0,selected=0,delay=4;std::vector<std::uint16_t> background;
    int scroll_y=0;unsigned pulse_level=100;int pulse_direction=-1;
    int bar_level=127,bar_direction=1;
    std::optional<SimulationTradeSource> source;std::shared_ptr<PickResult> picker;
    unsigned card_read=0; // frames of trade-loading.htm before memory card 2 is read
    std::array<int,4> list_box{32,110,608,390};
    auto open=[&](unsigned next){
        auto content=resources.page(pages[next]);auto image=resources.background(content.background);
        background.clear();for(auto p:image.pixels)background.push_back(((p>>19)&31)|((p>>6)&992)|((p<<7)&31744));
        if(next==3){
            bool found=false;for(auto& area:content.areas)if(area.target=="LIST_TRADE"){
                for(unsigned i=0;i<4;++i)list_box[i]=area.coordinates[i];found=true;break;
            }
            if(!found)throw std::runtime_error("Original trade list region absent");
            scroll_y=list_box[1];
        }
        page=next;choice=0;delay=4;
    };
    open(0);
    auto buttons_now=[&]{auto p=platform.pad();unsigned b=p.buttons;if(p.left_x<64)b|=Left;if(p.left_x>192)b|=Right;if(p.left_y<64)b|=Up;if(p.left_y>192)b|=Down;return b;};
    unsigned previous=buttons_now();std::array<unsigned,16> repeat{};auto deadline=SDL_GetTicksNS();
    auto load=[&](const std::filesystem::path& path){
        selected=0;source.reset();
        try{source.emplace(SimulationTradeSource::load(db,path));open(source->offers().empty()?14:3);}
        catch(const std::exception&){source.reset();open(12);audio.play(6);}
    };
    auto xy=[](int x,int y){return unsigned(std::uint16_t(x))|(unsigned(std::uint16_t(y))<<16);};
    auto fill=[&](int x,int y,int w,int h,unsigned color){unsigned packet[]={0x60000000u|color,xy(x,y),unsigned(w)|(unsigned(h)<<16)};gpu.submit(packet);};
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);if(!platform.poll())return TradeScreenAction::Closed;
        auto buttons=buttons_now();auto trigger=buttons&~previous,keys=trigger;previous=buttons;
        for(unsigned i=0;i<16;++i){if(!(buttons&(1u<<i)))repeat[i]=0;else if(++repeat[i]==15)keys|=1u<<i;else if(repeat[i]==20){repeat[i]=15;keys|=1u<<i;}}
        if(picker && picker->done.load(std::memory_order_acquire)){
            if(picker->error)open(11);else if(picker->path.empty())open(0);else load(std::filesystem::u8path(picker->path));
            picker.reset();keys=trigger=0;
        }
        if(card_read && !--card_read){
            // The original reads the other player's game file from memory card 2.
            auto& card=options.memory_cards->slot(1);auto file=card.formatted()?card.find(MemoryCardSlots::game_file):std::nullopt;
            std::vector<std::uint8_t> payload(file?file->size:0);
            if(!card.formatted())open(10);
            else if(!file || file->size<0x200+save_game_size)open(13);
            else if(!card.read(file->name,0,payload))open(9);
            else{selected=0;source.reset();
                try{source.emplace(db,std::span<const std::uint8_t>(payload).subspan(0x200,save_game_size));open(source->offers().empty()?14:3);}
                catch(const std::exception&){source.reset();open(12);audio.play(6);}}
            keys=trigger=0;
        }
        if(delay)--delay;
        else if(!picker && !card_read){
            if(page==3){
                int step=(keys&Down)?1:(keys&Up)?-1:0;
                if(step){int next=int(selected)+step;if(next<0 || next>=int(source->offers().size()))audio.play(6);else{selected=unsigned(next);audio.play(0);}}
                else if(keys&(Triangle|Square))return TradeScreenAction::Back;
                else if(keys&(Cross|Circle)){audio.play(5);open(4);}
            }else if(page==7){if(trigger&(Triangle|Square|Cross|Circle))return TradeScreenAction::Back;}
            else if(trigger&(Triangle|Square)){if(page==4)open(3);else return TradeScreenAction::Back;}
            else if(trigger&(Left|Right)){
                int next=int(choice)+((trigger&Left)?-1:1);if(next<0 || next>1)audio.play(6);else{choice=unsigned(next);pulse_level=100;audio.play(0);}
            }else if(trigger&(Cross|Circle)){
                audio.play(5);
                if(page==0){if(choice)return TradeScreenAction::Back;
                    if(options.memory_cards){open(2);card_read=30;}
                    else if(options.choose_save){auto path=options.choose_save();if(path)load(*path);else open(0);}
                    else {picker=std::make_shared<PickResult>();static const SDL_DialogFileFilter filter{"Turismo PC save","sav"};
                        SDL_ShowOpenFileDialog(picked,new std::shared_ptr<PickResult>(picker),nullptr,&filter,1,nullptr,false);open(2);}
                }else if(page==4){if(choice)open(3);else open(unsigned(source->buy(game,db,selected)));}
                else if(page==5 || page==6){if(choice)return TradeScreenAction::Back;open(3);}
                else {if(choice)return TradeScreenAction::Back;open(0);}
            }
        }
        gpu.reset();gpu.upload(0,0,640,480,background);unsigned clip=0xe4000000u|639|(479<<10);gpu.submit({&clip,1});
        // PC saves replace the original second memory card, while keeping the
        // original menu layout and confirmation flow.
        if(!options.memory_cards && page==0){fill(80,228,540,48,0);font.draw(0,108,234,"Choose another Turismo PC save file.");font.draw(0,108,257,"The source save will remain unchanged.");}
        if(!options.memory_cards && page==3){fill(80,132,445,25,0);font.draw(0,88,137,"Cars in the selected save:");}
        if(!options.memory_cards && page==4){fill(190,130,320,29,0);font.draw(0,214,137,"Selected save:");}
        if(page==3){
            auto [left,top,right,bottom]=list_box;if(bottom-top<30)throw std::runtime_error("Invalid trade list height");
            // Original scroll_list_draw keeps the pixel offset until the
            // selected row actually crosses an edge, including partial rows.
            int selected_bottom=scroll_y+int(selected)*30+30;
            if(selected_bottom>bottom)scroll_y-=selected_bottom-bottom;
            else if(selected_bottom-30<top)scroll_y+=top-(selected_bottom-30);
            unsigned begin=0xe3000000u|unsigned(left)|(unsigned(top)<<10),end=0xe4000000u|unsigned(right-1)|(unsigned(bottom-1)<<10);gpu.submit({&begin,1});gpu.submit({&end,1});
            for(unsigned i=0;i<source->offers().size();++i){int y=scroll_y+int(i)*30;if(y+30<=top || y>=bottom)continue;auto& offer=source->offers()[i];
                if(i==selected)fill(left+2,y+1,right-left,30,unsigned(bar_level));
                font.draw(0,left+8,y+6,offer.name);font.amount(0,right-8,y+6,unsigned(offer.total_price/100));
                fill(left,y+29,right-left,1,0x606060);
            }
            begin=0xe3000000u;gpu.submit({&begin,1});gpu.submit({&clip,1});
            fill(left,top,right-left,2,0x8080);fill(left,top,2,bottom-top,0x8080);
            fill(right,top,2,bottom-top+2,0x8080);fill(left,bottom,right-left,2,0x8080);
            // Original draw_selection_bar, normal single-player menu cadence.
            bar_level+=bar_direction*5;
            if(bar_level>=129){bar_direction=-1;bar_level=128;}
            if(bar_level<0){bar_direction=1;bar_level=0;}
        }else if(page==4 || page==5){
            const auto& offer=source->offers().at(selected);int y=page==4?172:158;
            fill(0,y,639,24,0);font.draw(0,(640-font.width(0,offer.name))/2,y,offer.name,0x7f7f7f);
            if(page==4){auto price=std::to_string(offer.total_price/100);for(int i=int(price.size())-3;i>0;i-=3)price.insert(i,",");
                fill(314,195,157,37,0);font.draw(1,320,205,price);}
        }
        if(page!=3 && page!=2 && page!=7){
            // Original US trade choice rectangles; darken the inactive option.
            constexpr int boxes[2][4]={{139,286,261,391},{357,282,491,392}};
            auto& inactive=boxes[choice^1];unsigned mode=0xe1000040u,packet[]={0x62808080u,xy(inactive[0],inactive[1]),unsigned(inactive[2]-inactive[0])|(unsigned(inactive[3]-inactive[1])<<16)};
            gpu.submit({&mode,1});gpu.submit(packet);
            auto& active=boxes[choice];unsigned shade=pulse_level|(pulse_level<<8)|(pulse_level<<16);
            unsigned pulse[]={0x62000000u|shade,xy(active[0],active[1]),unsigned(active[2]-active[0]+1)|(unsigned(active[3]-active[1]+1)<<16)};gpu.submit(pulse);
            pulse_level=std::uint8_t(int(pulse_level)+pulse_direction*5);
            if(pulse_level>100){pulse_direction=-1;pulse_level=100;}
            if(pulse_level<5){pulse_direction=1;pulse_level=0;}
        }
        font.amount(0,310,416,game.credits());
        if(game.current_car()>=0)font.draw(0,400,416,db.model_name(game.car(game.current_car())));
        platform.present_display(gpu,0,0,640,480);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=gpu.read_display(0,0,640,480);return image;};
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        if(options.music){auto song=options.music->render(unsigned(pcm.size()/2));
            if(options.observe_music)options.observe_music(frame,song);
            if(platform.queued_music_frames()>4410)platform.clear_music();platform.queue_music(song);}
        if(options.observe)options.observe(frame,page,selected,shown());
        if(options.max_frames && frame>=options.max_frames)return TradeScreenAction::FrameLimit;
        if(!options.fast){deadline+=16666667;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
