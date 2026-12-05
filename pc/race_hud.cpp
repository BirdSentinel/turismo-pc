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
std::string race_course_heading(std::string_view name){
    // US set_race_result_headings: strip the "ARCADE " and "2P " menu prefixes.
    if(name.substr(0,7)=="ARCADE ")name.remove_prefix(7);
    else if(name.substr(0,3)=="2P ")name.remove_prefix(3);
    return std::string(name);
}
std::string RaceHud::message(unsigned at) const{
    auto start=messages_.begin()+std::min<std::size_t>(at,messages_.size());
    return std::string(start,std::find(start,messages_.end(),0));
}
void RaceHud::draw_centered(unsigned face,int y,const std::string& text,unsigned tint){
    // center_text_entries: x=(320-width)/2 with the caption's own face.
    place(ScreenAnchor::Center,VerticalAnchor::Middle);
    font_.draw(face,(320-font_.width(face,text))/2,y,text,tint);
}
void RaceHud::set_caption(RaceCaption caption,std::string heading,unsigned session){
    if(session>1)throw std::invalid_argument("Invalid race session heading");
    caption_=caption;course_heading_=std::move(heading);
    // race_result_headings.c: "%s %s" with the ordinal and the Session label.
    session_heading_=std::string(session?"2nd":"1st")+" "+message(0x275);
}
void RaceHud::set_records(unsigned total,unsigned lap){record_total_=total;record_lap_=lap;}
void RaceHud::record_total(unsigned ms){if(!record_total_ || ms<record_total_)record_total_=ms;}
void RaceHud::record_lap(unsigned ms){if(!record_lap_ || ms<record_lap_)record_lap_=ms;}
void RaceHud::show_lap_time(unsigned ms,int rate){lap_banner_=race_time_text(ms);lap_banner_frames_=rate*3;}
void RaceHud::show_gap(int delta,int rate){
    // race_set_gap: the sign follows the live player's split, zero is blank,
    // and format_race_time's leading padding is removed.
    char sign=delta?(delta<0?'-':'+'):' ';
    std::string text=delta?race_time_text(unsigned(delta<0?-delta:delta)):std::string("0:00:00");
    text.erase(0,text.find_first_not_of(' '));
    gap_banner_=sign+text;gap_banner_frames_=rate*3;
}
void RaceHud::update(bool replay){
    if(lap_banner_frames_)--lap_banner_frames_;
    if(gap_banner_frames_)--gap_banner_frames_;
    if(replay && ++replay_blink_>=7)replay_blink_=-3;
}
void RaceHud::draw_start_countdown(const RaceTiming& timing,int y){
    // start_countdown.c: digits at x=0x97, then the centered START label;
    // the tint alternates red/yellow on every drawn frame.
    if(!timing.countdown_frames() || timing.countdown_seconds()>=4)return;
    place(ScreenAnchor::Center,VerticalAnchor::Middle);
    auto seconds=timing.countdown_seconds();auto tint=(blink_++&1)?0x8080u:0x80u;
    if(seconds)font_.draw(3,0x97,y,std::to_string(seconds),tint);
    else draw_centered(3,y,message(0x245),tint);
}
void RaceHud::draw_replay_start(const RaceTiming& timing){
    // replay_start_captions.c: course heading and the blinking Replay caption.
    if(!timing.countdown_frames())return;
    draw_centered(3,0x44,course_heading_);
    if(replay_blink_>=0)draw_centered(3,0x60,message(0x1fd));
}
RaceHud::RaceHud(PrimitiveRenderer& renderer,const std::filesystem::path& data):font_(renderer,read_file(data/"GAMEFONT.DAT"),5),renderer_(renderer),messages_(Archive(read_file(data/"MESSAGES.DAT")).extract(0)){
    // Off/On belongs to the menu locale bank, not the race HUD text bank.
    auto menu=Archive(read_file(data/"MESSAGES.DAT")).extract(6);
    for(unsigned i=0;i<2;++i){auto start=menu.begin()+i*5;ghost_settings_[i]=std::string(start,std::find(start,menu.end(),0));}
    renderer_.upload_tim(unpack_gtzip(wheel_icon_tim),0x7c01a0,0x6201a0);
}
void RaceHud::draw_pause(unsigned selected,unsigned blink_frame,bool ghost_menu,bool ghost_visible,bool qualifying,PracticePauseMode practice,bool options_item){
    // Original US qualifying list is {Continue, Skip Qualify, Exit}.
    std::array<std::string,5> labels;unsigned count=ghost_menu || qualifying?3:2;
    std::array<unsigned,5> offsets={0x6b,qualifying?0x22au:ghost_menu?0xd5u:0xc5u,0xc5};int maximum=0;
    if(practice==PracticePauseMode::BeforeQualifying){offsets={0x6b,0x1a3,0x25f,0x22a,0xc5};count=5;}
    if(practice==PracticePauseMode::BeforeFinal){offsets={0x6b,0x1a3,0x24e,0xc5};count=4;}
    for(unsigned i=0;i<count;++i){auto start=messages_.begin()+offsets[i];labels[i]=std::string(start,std::find(start,messages_.end(),0));
        if(maximum<int(labels[i].size()))maximum=static_cast<int>(labels[i].size())-1;}
    // Box sizing uses the original base label, before appending Off/On.
    if(ghost_menu)labels[1]+=" "+ghost_settings_[ghost_visible?1:0];
    // PC extension (RacePause::set_options_menu): Options before the last row.
    std::array<std::string,6> rows;std::copy_n(labels.begin(),count,rows.begin());
    if(options_item){rows[count]=rows[count-1];rows[count-1]="Options";++count;maximum=std::max(maximum,6);}
    int width=maximum*9+4,height=count*10+4,x=(320-width)/2,y=(240-height)/2;
    place(ScreenAnchor::Center,VerticalAnchor::Middle);
    const std::uint32_t mode=0xe1000040;renderer_.submit({&mode,1});
    const std::uint32_t background[]={0x62606060u,unsigned(x)|(unsigned(y)<<16),unsigned(width+1)|(unsigned(height+1)<<16)};
    renderer_.submit(background);
    for(unsigned i=0;i<count;++i)font_.draw(1,x+(width-font_.width(1,rows[i]))/2,y+3+i*10,rows[i],(blink_frame&1)&&i==selected?0x80:0x808080);
}
void RaceHud::draw_map(std::span<const CarSlot> cars){
    // US course_map: the course texture already contains the 96x96 map.
    // Skip its first sixteen rows and draw the remaining eighty at (0,160).
    place(ScreenAnchor::Left,VerticalAnchor::Bottom);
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
    // Widescreen: full-width bars span the frame, the panel stays centred.
    place(ScreenAnchor::Stretch,VerticalAnchor::Bottom);rectangle(0,216,320,24,0);
    place(ScreenAnchor::Stretch,VerticalAnchor::Top);
    rectangle(0,0,320,28,0xaa162c);rectangle(0,28,320,20,0);rectangle(0,41,320,1,0xff);
    place(ScreenAnchor::Center,VerticalAnchor::Middle);
    const std::uint32_t mode=0xe1000200u;renderer_.submit({&mode,1});rectangle(8,56,304,148,0,true);
    const std::uint32_t clip_start=0xe3000000u|8|(64<<10),clip_end=0xe4000000u|311|(195<<10);
    renderer_.submit({&clip_start,1});renderer_.submit({&clip_end,1});description.draw(exam.index,64-input.scroll_pixels());
    const std::uint32_t restore_start=0xe3000000u,restore_end=0xe4000000u|319|(239<<10);renderer_.submit({&restore_start,1});renderer_.submit({&restore_end,1});
    const char* groups[]={"B","A","IA"};auto title=message(0x136)+"/"+groups[exam.group]+"-"+std::to_string(exam.test+1);
    place(ScreenAnchor::Left,VerticalAnchor::Top);font_.draw(3,16,5,title);
    auto label=message(0x13f);place(ScreenAnchor::Right,VerticalAnchor::Top);font_.draw(1,304-font_.width(1,label),32,label);
    place(ScreenAnchor::Center,VerticalAnchor::Bottom);
    unsigned level=input.blink()&7;if(input.blink()&8)level^=7;level<<=5;unsigned highlight=level|(level<<8);
    for(unsigned i=0;i<2;++i){int x=64+96*i;rectangle(x,209,96,16,0x404040);rectangle(x+1,210,94,14,input.choice()==i?highlight:0);
        auto text=message(i?0x169:0x3b);font_.draw(1,x+(96-font_.width(1,text))/2,213,text);}
}
void RaceHud::draw_license(const CarSlot& slot,const RaceTiming& timing,const LicenseDefinition& exam,int outcome,unsigned time,bool result_screen,unsigned lap_limit){
    // license_overlay_draw: finish phase 4 is draw_license_result_screen, every
    // other phase (including the one-second phase 3 after the result) is the HUD.
    if(!outcome || !result_screen){
        // license_test_hud (US): countdown, total time, lap list, lap banner,
        // meter and status banner. It draws no title of its own.
        draw_start_countdown(timing,0x44+28);
        place(ScreenAnchor::Left,VerticalAnchor::Top);
        font_.draw(1,0x10,0x10,"Total Time",0x4080); // total_time_display.c literal
        font_.draw_mono(1,0x10,0x1a,race_time_text(slot.phys.finished?slot.finish_time:timing.elapsed_ms()),0x4080);
        // lap_time_list.c: recorded laps only, at most three rows.
        font_.draw(1,0x10,0x26,message(0x125),0x4080);
        std::vector<int> laps;for(auto& result:timing.laps())if(!result.car)laps.push_back(result.lap_ms);
        unsigned count=lap_limit?lap_limit:100,start=std::min<unsigned>(laps.size(),count-1);start=start>2?start-2:0;
        for(unsigned i=0;i<std::min(count,3u);++i){auto n=start+i;font_.draw_mono(1,0x10,0x30+i*10,race_time_text(n<laps.size()?unsigned(laps[n]):0u),0x4080);}
        place(ScreenAnchor::Center,VerticalAnchor::Middle);
        if(lap_banner_frames_)font_.draw(2,0x78,0x42,lap_banner_,0x80);
        place(ScreenAnchor::Right,VerticalAnchor::Bottom);
        if(meter_max_)draw_meter(slot.phys,0xee,0x96);
        draw_status(slot.phys,0x44,outcome?3:0); // finish phase 3 suppresses it
        return;
    }
    // license_result_draw.c (US). Reverse the PS1 OT: header bars first.
    auto rectangle=[&](int x,int y,int w,int h,unsigned rgb){const std::uint32_t packet[]={0x60000000u|rgb,unsigned(x)|(unsigned(y)<<16),unsigned(w)|(unsigned(h)<<16)};renderer_.submit(packet);};
    place(ScreenAnchor::Stretch,VerticalAnchor::Bottom);rectangle(0,216,320,24,0);
    place(ScreenAnchor::Stretch,VerticalAnchor::Top);
    rectangle(0,0,320,28,0xaa162c);rectangle(0,28,320,20,0);rectangle(0,41,320,1,0xff);
    // draw_license_title / draw_license_examination.
    const char* groups[]={"B","A","IA"};auto title=message(0x136)+"/"+groups[std::min<unsigned>(exam.group,2)]+"-"+std::to_string(exam.test+1);
    place(ScreenAnchor::Left,VerticalAnchor::Top);font_.draw(3,0x10,0x11,title);
    auto label=message(0x13f);place(ScreenAnchor::Right,VerticalAnchor::Top);font_.draw(1,304-font_.width(1,label),0x20,label);
    // Label tables centred by center_race_labels: banner labels with face 2,
    // caption labels (Pass/Fail) with face 3.
    draw_centered(2,0x40,message(0x291));
    if(time<3600000)draw_centered(2,0x90,race_time_text(time));
    draw_centered(2,0xd1,message(0x1cb));
    draw_centered(3,0x60,message(outcome==1?0x315:0x306));
}
void RaceHud::draw_finish(const RaceFinish& finish,std::span<const CarSlot> cars,const SystemData& system){
    auto message=[&](unsigned at){auto start=messages_.begin()+std::min<std::size_t>(at,messages_.size());
        return std::string(start,std::find(start,messages_.end(),0));};
    auto caption=[&](unsigned at,int y){auto text=message(at);font_.draw(3,(320-font_.width(3,text))/2,y,text);};
    place(ScreenAnchor::Center,VerticalAnchor::Middle);
    if(!finish.results_visible()){caption(0x09b,68);return;}
    place(ScreenAnchor::Stretch,VerticalAnchor::Top);
    const std::uint32_t band[]={0x60000070,0,320|(25<<16)};renderer_.submit(band);
    const std::uint32_t edge[]={0x60000000,24<<16,320|(25<<16)};renderer_.submit(edge);
    place(ScreenAnchor::Center,VerticalAnchor::Top);
    caption(0x205,12);
    place(ScreenAnchor::Center,VerticalAnchor::Middle);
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
    // No original draw prompts during finish phase 9 (championship_finish.c).
}
bool RaceHud::draw_status(const CarPhys& car,int y,int finish_phase){
    // Original US race_status_banner and centered track-banner locale labels.
    if(finish_phase)return false;
    unsigned offset=0,tint=0x808080;
    switch(car.f7ac){case 1:offset=0x2f2;tint=0x80;break;case 11:offset=0x057;break;
        case 4:offset=0x0a3;tint=0x8080;break;case 5:offset=0x1f3;tint=0x8000;break;
        case 6:offset=0x0e4;tint=0x8000;break;default:return false;}
    auto start=messages_.begin()+offset;std::string text(start,std::find(start,messages_.end(),0));
    place(ScreenAnchor::Center,VerticalAnchor::Middle);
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
    font_.draw(1,16,y,message(0x11e),0x4080);font_.draw(2,16,y+9,std::to_string(std::min(lap,99u))+"/"+std::to_string(std::min(total,99u)),0x4080);
    if(slot.phys.finished){auto start=messages_.begin()+0x9b;std::string text(start,std::find(start,messages_.end(),0));
        font_.draw(3,(320-font_.width(3,text))/2,48,text);
    }else if(timing.countdown_frames() && timing.countdown_seconds()<4){
        auto sec=timing.countdown_seconds();auto text=sec?std::to_string(sec):message(0x245);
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
    place(ScreenAnchor::Center,VerticalAnchor::Middle);
    // US speed_test_draw order and coordinates, using the original locale bank.
    if(phase==6)center(3,68,message(0x114)+" "+race_time_text(goal),0x4080);
    else if(phase==7)center(3,68,peak,0x4080);
    auto seconds=timing.countdown_seconds();
    if(seconds)center(3,68,message(kind==0?0x00b:kind==1?0x000:0x183),0x808080);
    if(timing.countdown_frames() && seconds<4){auto text=seconds?std::to_string(seconds):message(0x245);auto tint=(blink_++&1)?0x8080u:0x80u;
        font_.draw(3,seconds?151:(320-font_.width(3,text))/2,seconds?112:96,text,tint);}
    if(meter_max_){place(ScreenAnchor::Right,VerticalAnchor::Bottom);draw_meter(slot.phys);place(ScreenAnchor::Center,VerticalAnchor::Middle);}
    if(kind<2){const auto& splits=timing.distance_times();
        for(unsigned i=speed_checkpoint_;i<5;++i)if(splits[i]){speed_checkpoint_=i+1;
            if(i>=2 && !(kind==0?i==3:i==4)){speed_split_time_=splits[i];speed_split_expires_=timing.clock_ticks()+(rate*3-1)*(rate==60?50:100);}}
        if(timing.clock_ticks()<speed_split_expires_)font_.draw(2,120,66,race_time_text(speed_split_time_),0x80);
    }
    if(draw_status(slot.phys,68,phase))speed_split_expires_=0;
    place(ScreenAnchor::Left,VerticalAnchor::Bottom);
    if(kind<2){font_.draw_mono(2,16,200,race_time_text(goal),0x80);
        if(slot.phys.finished && (!best || slot.finish_time<best))best=slot.finish_time;
        place(ScreenAnchor::Right,VerticalAnchor::Top);
        font_.draw(1,224,16,message(0x2cd),0x4080);font_.draw_mono(1,224,26,race_time_text(best),0x4080);
    }else font_.draw(2,16,200,peak,0x80);
}
void RaceHud::draw(const CarSlot& slot,const RaceTiming& timing,unsigned limit,bool show_position,int finish_phase,bool show_tires,bool replay){
    // US arcade_draw / time_attack_draw / championship_draw call order:
    // start caption + countdown, race_times, lap banner, gap banner and
    // draw_race_hud. The PS1 head-inserts each primitive into the HUD
    // ordering table, so the native submission order is reversed.
    // Widescreen anchors: left column, right column (meter, tires, records)
    // and centred captions keep the original 4:3 offsets from their edge.
    place(ScreenAnchor::Right,VerticalAnchor::Bottom);
    if(show_tires)draw_tires(slot.phys,216,192);
    place(ScreenAnchor::Left,VerticalAnchor::Bottom);
    if(replay && replay_blink_>=0)font_.draw(1,0x10,0xd8,message(0x1fd));
    place(ScreenAnchor::Left,VerticalAnchor::Top);
    // draw_race_hud: meter, status banner, lap counter and race position.
    if(show_position){
        // US draw_player_race_position: inclusive black box and ordinal glyphs.
        const std::uint32_t box[]={0x60000000,64|(16<<16),35|(25<<16)};renderer_.submit(box);
        const char* suffixes[]={"st","nd","rd","th","th","th"};
        int rank=std::clamp<int>(slot.phys.rank,1,6);
        font_.draw(3,67,16,std::to_string(rank),0x4080);font_.draw(2,80,23,suffixes[rank-1],0x4080);
    }
    unsigned total=limit?limit:std::max<int>(slot.phys.lap,1),lap=std::clamp<int>(slot.phys.lap,1,total);
    font_.draw(1,16,16,message(0x11e),0x4080);
    font_.draw(2,16,25,std::to_string(std::min(lap,99u))+"/"+std::to_string(std::min(total,99u)),0x4080);
    draw_status(slot.phys,68,finish_phase);
    place(ScreenAnchor::Right,VerticalAnchor::Bottom);
    if(meter_max_)draw_meter(slot.phys);
    place(ScreenAnchor::Center,VerticalAnchor::Middle);
    // race_gap_banner_draw -> draw_split_time_delta (single screen).
    if(gap_banner_frames_ && !gap_banner_.empty()){
        unsigned tint=gap_banner_[0]=='+'?0x8080u:gap_banner_[0]=='-'?0x8000u:0x808080u;
        font_.draw_mono(1,120,finish_phase?106:82,gap_banner_,tint);
    }
    // lap_time_banner_draw -> lap_record_banner (US: no "Lap " prefix).
    if(lap_banner_frames_)font_.draw(2,0x78,0x42,lap_banner_,0x80);
    // race_times: total time, lap time list, total record and fastest lap.
    place(ScreenAnchor::Right,VerticalAnchor::Top);
    font_.draw(1,0xe0,0x26,message(0x075),0x4080);font_.draw_mono(1,0xe0,0x30,race_time_text(record_lap_),0x4080);
    font_.draw(1,0xe0,0x10,message(0x2cd),0x4080);font_.draw_mono(1,0xe0,0x1a,race_time_text(record_total_),0x4080);
    place(ScreenAnchor::Left,VerticalAnchor::Top);
    font_.draw(1,16,70,message(0x125),0x4080);
    std::vector<int> laps;for(auto& result:timing.laps())if(!result.car)laps.push_back(result.lap_ms);
    unsigned count=limit?limit:100,start=std::min<unsigned>(laps.size(),count-1);start=start>2?start-2:0;
    for(unsigned i=0;i<std::min(count,3u);++i){auto n=start+i;
        int time=n<laps.size()?laps[n]:n==laps.size() && !slot.phys.finished?timing.current_lap_ms(slot.phys):-1;
        font_.draw_mono(1,16,80+i*10,race_time_text(time),0x4080);
    }
    font_.draw(1,16,48,message(0x2db),0x4080);
    font_.draw_mono(1,16,58,race_time_text(slot.phys.finished?slot.finish_time:timing.elapsed_ms()),0x4080);
    // championship_start_caption.c / race_title_countdown.c.
    const bool titled=timing.countdown_seconds()!=0;int y=0x44;
    switch(caption_){
    case RaceCaption::ArcadeTimeTrial:case RaceCaption::TimeTrial:
        if(titled){draw_centered(3,y,message(caption_==RaceCaption::ArcadeTimeTrial?0x2ba:0x27e));y+=44;}else y+=28;
        break;
    case RaceCaption::Qualify:
        // Championship qualifying never requests the second (session) line.
        if(titled){draw_centered(3,y,message(0x1e4));y+=72;}else y+=28;
        break;
    case RaceCaption::Final:
        if(titled){draw_centered(3,y,course_heading_);y+=72;}else y+=56;
        break;
    case RaceCaption::TestRun:
        if(titled){draw_centered(3,y,message(0x2a8));draw_centered(3,y+28,session_heading_);y+=72;}else y+=56;
        break;
    case RaceCaption::None:y=titled?140:124;break;
    }
    draw_start_countdown(timing,y);
}
}
