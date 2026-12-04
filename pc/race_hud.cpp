#include "race_hud.hpp"
#include <algorithm>
#include <cstdio>
#include "generated/native/wheel_icon.hpp"
extern "C" {int tire_temperature_color(int);}
namespace turismo {
std::string race_time_text(unsigned time){
    if(!time || time==0xffffffffu)return "--:--:---";
    time=std::min(time,35999999u);unsigned ms=time%1000,sec=time/1000%60,min=time/60000%60,hr=time/3600000;
    char text[32];if(!hr)std::snprintf(text,sizeof(text),"%2u:%02u:%03u",min,sec,ms);
    else std::snprintf(text,sizeof(text),"%u-%02u'%02u\"%u",hr,min,sec,ms/100);
    return text;
}
RaceHud::RaceHud(PrimitiveRenderer& renderer,const std::filesystem::path& data):font_(renderer,read_file(data/"GAMEFONT.DAT"),5),renderer_(renderer),messages_(Archive(read_file(data/"MESSAGES.DAT")).extract(0)){
    // Off/On belongs to the menu locale bank, not the race HUD text bank.
    auto menu=Archive(read_file(data/"MESSAGES.DAT")).extract(6);
    for(unsigned i=0;i<2;++i){auto start=menu.begin()+i*5;ghost_settings_[i]=std::string(start,std::find(start,menu.end(),0));}
    renderer_.upload_tim(unpack_gtzip(wheel_icon_tim),0x7c01a0,0x6201a0);
}
void RaceHud::draw_pause(unsigned selected,unsigned blink_frame,bool ghost_menu,bool ghost_visible,bool qualifying,PracticePauseMode practice){
    // Original US qualifying list is {Continue, Skip Qualify, Exit}.
    std::array<std::string,5> labels;unsigned count=ghost_menu || qualifying?3:2;
    std::array<unsigned,5> offsets={0x6b,qualifying?0x22au:ghost_menu?0xd5u:0xc5u,0xc5};int maximum=0;
    if(practice==PracticePauseMode::BeforeQualifying){offsets={0x6b,0x1a3,0x25f,0x22a,0xc5};count=5;}
    if(practice==PracticePauseMode::BeforeFinal){offsets={0x6b,0x1a3,0x24e,0xc5};count=4;}
    for(unsigned i=0;i<count;++i){auto start=messages_.begin()+offsets[i];labels[i]=std::string(start,std::find(start,messages_.end(),0));
        if(maximum<int(labels[i].size()))maximum=static_cast<int>(labels[i].size())-1;}
    // Box sizing uses the original base label, before appending Off/On.
    if(ghost_menu)labels[1]+=" "+ghost_settings_[ghost_visible?1:0];
    int width=maximum*9+4,height=count*10+4,x=(320-width)/2,y=(240-height)/2;
    const std::uint32_t mode=0xe1000040;renderer_.submit({&mode,1});
    const std::uint32_t background[]={0x62606060u,unsigned(x)|(unsigned(y)<<16),unsigned(width+1)|(unsigned(height+1)<<16)};
    renderer_.submit(background);
    for(unsigned i=0;i<count;++i)font_.draw(1,x+(width-font_.width(1,labels[i]))/2,y+3+i*10,labels[i],(blink_frame&1)&&i==selected?0x80:0x808080);
}
void RaceHud::draw_map(std::span<const CarSlot> cars){
    // US course_map: the course texture already contains the 96x96 map.
    // Skip its first sixteen rows and draw the remaining eighty at (0,160).
    const std::uint32_t page=0xe1000206;renderer_.submit({&page,1});
    const std::uint32_t sprite[]={0x65808080,160u<<16,0x181a1080,0x500060};
    renderer_.submit(sprite);
    auto marker=[&](const CarSlot& car,bool outline,unsigned color){
        int x=48+((static_cast<std::int16_t>(car.world_pos[0]>>16)*163)>>12);
        int y=192-((static_cast<std::int16_t>(car.world_pos[2]>>16)*163)>>12);
        int size=outline?4:2,offset=outline?2:1;
        const std::uint32_t rect[]={0x60000000u|color,
            std::uint16_t(x-offset)|(std::uint32_t(std::uint16_t(y-offset))<<16),
            std::uint32_t(size)|(std::uint32_t(size)<<16)};
        renderer_.submit(rect);
    };
    // Reverse the original head-inserted ordering table; player stays on top.
    for(std::size_t i=cars.size();i>1;--i)if(cars[i-1].flags&1)marker(cars[i-1],true,0);
    for(std::size_t i=cars.size();i>1;--i)if(cars[i-1].flags&1)marker(cars[i-1],false,0xff00);
    if(!cars.empty() && (cars[0].flags&1)){marker(cars[0],true,0);marker(cars[0],false,0xff);}
}
void RaceHud::draw_license_briefing(const LicenseDefinition& exam,LicenseDescription& description,const LicenseBriefing& input){
    auto rectangle=[&](int x,int y,int w,int h,unsigned rgb,bool blend=false){const std::uint32_t packet[]={ (blend?0x62000000u:0x60000000u)|rgb,unsigned(x)|(unsigned(y)<<16),unsigned(w)|(unsigned(h)<<16)};renderer_.submit(packet);};
    auto message=[&](unsigned at){auto start=messages_.begin()+at;return std::string(start,std::find(start,messages_.end(),0));};
    // Original Western panel and header rectangles; reverse the PS1 OT order.
    rectangle(0,0,320,28,0xaa162c);rectangle(0,28,320,20,0);rectangle(0,216,320,24,0);rectangle(0,41,320,1,0xff);
    const std::uint32_t mode=0xe1000200u;renderer_.submit({&mode,1});rectangle(8,56,304,148,0,true);
    const std::uint32_t clip_start=0xe3000000u|8|(64<<10),clip_end=0xe4000000u|311|(195<<10);
    renderer_.submit({&clip_start,1});renderer_.submit({&clip_end,1});description.draw(exam.index,64-input.scroll_pixels());
    const std::uint32_t restore_start=0xe3000000u,restore_end=0xe4000000u|319|(239<<10);renderer_.submit({&restore_start,1});renderer_.submit({&restore_end,1});
    const char* groups[]={"B","A","IA"};auto title=message(0x136)+"/"+groups[exam.group]+"-"+std::to_string(exam.test+1);
    font_.draw(3,16,5,title);auto label=message(0x13f);font_.draw(1,304-font_.width(1,label),32,label);
    unsigned level=input.blink()&7;if(input.blink()&8)level^=7;level<<=5;unsigned highlight=level|(level<<8);
    for(unsigned i=0;i<2;++i){int x=64+96*i;rectangle(x,209,96,16,0x404040);rectangle(x+1,210,94,14,input.choice()==i?highlight:0);
        auto text=message(i?0x169:0x3b);font_.draw(1,x+(96-font_.width(1,text))/2,213,text);}
}
void RaceHud::draw_license(const CarSlot& slot,const RaceTiming& timing,const LicenseDefinition& exam,int outcome,unsigned time,bool prompt){
    const char* groups[]={"B","A","IA"};auto title=std::string("License/")+groups[exam.group]+"-"+std::to_string(exam.test+1);
    font_.draw(2,16,16,title);
    if(!outcome){if(meter_max_)draw_meter(slot.phys);font_.draw(1,16,42,"Total Time",0x4080);font_.draw_mono(1,16,53,race_time_text(timing.elapsed_ms()),0x4080);
        if(timing.countdown_frames() && timing.countdown_seconds()<4){auto seconds=timing.countdown_seconds();auto text=seconds?std::to_string(seconds):std::string("GO!");font_.draw(3,(320-font_.width(3,text))/2,100,text);}
        draw_status(slot.phys,68,0);}
    else{auto text=outcome==1?"Passed":"Failed";font_.draw(3,(320-font_.width(3,text))/2,96,text);
        if(time<3600000){auto value=race_time_text(time);font_.draw(2,(320-font_.width(2,value))/2,144,value);}
        if(prompt)font_.draw(1,80,209,"Press any button");}
}
void RaceHud::draw_finish(const RaceFinish& finish,std::span<const CarSlot> cars,const SystemData& system){
    auto message=[&](unsigned at){auto start=messages_.begin()+std::min<std::size_t>(at,messages_.size());
        return std::string(start,std::find(start,messages_.end(),0));};
    auto caption=[&](unsigned at,int y){auto text=message(at);font_.draw(3,(320-font_.width(3,text))/2,y,text);};
    if(!finish.results_visible()){caption(0x09b,68);return;}
    const std::uint32_t band[]={0x60000070,0,320|(25<<16)};renderer_.submit(band);
    const std::uint32_t edge[]={0x60000000,24<<16,320|(25<<16)};renderer_.submit(edge);
    caption(0x205,12);
    auto order=finish.order();if(order.empty())return;
    auto leader=cars[order[0]].finish_time;
    for(unsigned place=0;place<std::min<unsigned>(finish.rows(),order.size());++place){
        const auto& car=cars[order[place]];int y=68+place*18;unsigned tint=car.driver==1?0x808000:0x808080;
        font_.draw_mono(2,16,y,std::to_string(place+1),tint,10);
        font_.draw(2,32,y,system.car_names.at(car.car_index),tint);
        if(place && car.finish_time==0xffffffffu){auto text=message(0x20f);font_.draw(2,304-font_.width(2,text),y,text,tint);}
        else {std::string text;
            if(!place)text=race_time_text(leader);
            else {unsigned gap=std::min(car.finish_time-leader,99999999u);char buffer[32];std::snprintf(buffer,sizeof(buffer),"%+5d'%03u\"",int(gap/1000),gap%1000);text=buffer;}
            font_.draw_mono(2,204,y,text,tint,10);
        }
    }
    if(finish.phase()==9)font_.draw(1,112,220,"X / Enter",0x808080);
}
bool RaceHud::draw_status(const CarPhys& car,int y,int finish_phase){
    // Original US race_status_banner and centered track-banner locale labels.
    if(finish_phase)return false;
    unsigned offset=0,tint=0x808080;
    switch(car.f7ac){case 1:offset=0x2f2;tint=0x80;break;case 11:offset=0x057;break;
        case 4:offset=0x0a3;tint=0x8080;break;case 5:offset=0x1f3;tint=0x8000;break;
        case 6:offset=0x0e4;tint=0x8000;break;default:return false;}
    auto start=messages_.begin()+offset;std::string text(start,std::find(start,messages_.end(),0));
    font_.draw(2,(320-font_.width(2,text))/2,y,text,tint);return true;
}
void RaceHud::draw_tires(const CarPhys& car,int x,int y){
    // Reverse the original head-inserted OT: raw icon, then four inclusive
    // 3x7 temperature bars over the tire interiors.
    const std::uint32_t page=0xe1000206;renderer_.submit({&page,1});
    const std::uint32_t sprite[]={0x65000000u,std::uint16_t(x)|(std::uint32_t(std::uint16_t(y))<<16),0x1f1a6280,0x1a0010};
    renderer_.submit(sprite);
    for(unsigned i=0;i<4;++i){int left=x+(i%2?12:1),top=y+(i/2?17:2);
        const std::uint32_t bar[]={0x60000000u|unsigned(tire_temperature_color(car.w[i].temperature_index)),
            std::uint16_t(left)|(std::uint32_t(std::uint16_t(top))<<16),3|(7<<16)};
        renderer_.submit(bar);
    }
}
void RaceHud::draw_split(const CarSlot& slot,const RaceTiming& timing,unsigned limit,unsigned player,int finish_phase){
    // US split_hud places each player's instruments in a 320x120 viewport.
    int y=player?16:4;
    if(meter_max_)draw_meter(slot.phys,238,player?42:30);
    const std::uint32_t box[]={0x60000000,64u|(unsigned(y)<<16),35|(25<<16)};renderer_.submit(box);
    int rank=std::clamp<int>(slot.phys.rank,1,2);
    font_.draw(3,67,y,std::to_string(rank),0x4080);font_.draw(2,80,y+7,rank==1?"st":"nd",0x4080);
    unsigned total=limit?limit:std::max<int>(slot.phys.lap,1),lap=std::clamp<int>(slot.phys.lap,1,total);
    font_.draw(1,16,y,"LAP",0x4080);font_.draw(2,16,y+9,std::to_string(std::min(lap,99u))+"/"+std::to_string(std::min(total,99u)),0x4080);
    if(slot.phys.finished){auto start=messages_.begin()+0x9b;std::string text(start,std::find(start,messages_.end(),0));
        font_.draw(3,(320-font_.width(3,text))/2,48,text);
    }else if(timing.countdown_frames() && timing.countdown_seconds()<4){
        auto sec=timing.countdown_seconds();auto text=sec?std::to_string(sec):std::string("GO!");
        font_.draw(3,(320-font_.width(3,text))/2,48,text,(blink_++&1)?0x8080:0x80);
    }
    draw_status(slot.phys,player?20:8,finish_phase);
    draw_tires(slot.phys,16,player?84:72);
}
void RaceHud::draw_speed_test(const CarSlot& slot,const RaceTiming& timing,unsigned kind,unsigned maximum,unsigned best,int phase,int rate){
    if(kind>2 || (rate!=30 && rate!=60))throw std::invalid_argument("Invalid speed-test HUD");
    auto message=[&](unsigned at){auto start=messages_.begin()+at;return std::string(start,std::find(start,messages_.end(),0));};
    auto center=[&](unsigned face,int y,const std::string& text,unsigned tint){font_.draw(face,(320-font_.width(face,text))/2,y,text,tint);};
    auto peak="Max "+std::to_string(maximum)+"mph";
    auto goal=slot.phys.finished?slot.finish_time:unsigned(std::max(0,timing.current_lap_ms(slot.phys)));
    // US speed_test_draw order and coordinates, using the original locale bank.
    if(phase==6)center(3,68,message(0x114)+" "+race_time_text(goal),0x4080);
    else if(phase==7)center(3,68,peak,0x4080);
    auto seconds=timing.countdown_seconds();
    if(seconds)center(3,68,message(kind==0?0x00b:kind==1?0x000:0x183),0x808080);
    if(timing.countdown_frames() && seconds<4){auto text=seconds?std::to_string(seconds):message(0x245);auto tint=(blink_++&1)?0x8080u:0x80u;
        font_.draw(3,seconds?151:(320-font_.width(3,text))/2,seconds?112:96,text,tint);}
    if(meter_max_)draw_meter(slot.phys);
    if(kind<2){const auto& splits=timing.distance_times();
        for(unsigned i=speed_checkpoint_;i<5;++i)if(splits[i]){speed_checkpoint_=i+1;
            if(i>=2 && !(kind==0?i==3:i==4)){speed_split_time_=splits[i];speed_split_expires_=timing.clock_ticks()+(rate*3-1)*(rate==60?50:100);}}
        if(timing.clock_ticks()<speed_split_expires_)font_.draw(2,120,66,race_time_text(speed_split_time_),0x80);
    }
    if(draw_status(slot.phys,68,phase))speed_split_expires_=0;
    if(kind<2){font_.draw_mono(2,16,200,race_time_text(goal),0x80);
        if(slot.phys.finished && (!best || slot.finish_time<best))best=slot.finish_time;
        font_.draw(1,224,16,message(0x2cd),0x4080);font_.draw_mono(1,224,26,race_time_text(best),0x4080);
    }else font_.draw(2,16,200,peak,0x80);
}
void RaceHud::draw(const CarSlot& slot,const RaceTiming& timing,unsigned limit,bool show_position,int finish_phase,bool show_tires){
    if(meter_max_)draw_meter(slot.phys);
    if(show_position){
        // US draw_player_race_position: inclusive black box and ordinal glyphs.
        const std::uint32_t box[]={0x60000000,64|(16<<16),35|(25<<16)};renderer_.submit(box);
        const char* suffixes[]={"st","nd","rd","th","th","th"};
        int rank=std::clamp<int>(slot.phys.rank,1,6);
        font_.draw(3,67,16,std::to_string(rank),0x4080);font_.draw(2,80,23,suffixes[rank-1],0x4080);
    }
    // US lap_counter_draw, race_times, total_time_display and lap_time_list.
    unsigned total=limit?limit:std::max<int>(slot.phys.lap,1),lap=std::clamp<int>(slot.phys.lap,1,total);
    font_.draw(1,16,16,"LAP",0x4080);
    font_.draw(2,16,25,std::to_string(std::min(lap,99u))+"/"+std::to_string(std::min(total,99u)),0x4080);
    font_.draw(1,16,48,"Total Time",0x4080);
    font_.draw_mono(1,16,58,race_time_text(slot.phys.finished?slot.finish_time:timing.elapsed_ms()),0x4080);
    font_.draw(1,16,70,"Lap Time",0x4080);
    std::vector<int> laps;for(auto& result:timing.laps())if(!result.car)laps.push_back(result.lap_ms);
    unsigned count=limit?limit:100,start=std::min<unsigned>(laps.size(),count-1);start=start>2?start-2:0;
    for(unsigned i=0;i<std::min(count,3u);++i){auto n=start+i;
        int time=n<laps.size()?laps[n]:n==laps.size() && !slot.phys.finished?timing.current_lap_ms(slot.phys):-1;
        font_.draw_mono(1,16,80+i*10,race_time_text(time),0x4080);
    }
    // Original countdown alternates red/yellow and retains GO for its last second.
    if(timing.countdown_frames() && timing.countdown_seconds()<4){
        auto sec=timing.countdown_seconds();auto text=sec?std::to_string(sec):std::string("GO!");
        int x=sec?151:(320-font_.width(3,text))/2;
        font_.draw(3,x,sec?140:124,text,(blink_++&1)?0x8080:0x80);
    }
    draw_status(slot.phys,68,finish_phase);
    if(show_tires)draw_tires(slot.phys,216,192);
}
}
