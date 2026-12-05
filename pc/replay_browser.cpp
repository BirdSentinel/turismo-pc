#include "replay_browser.hpp"
#include "menu.hpp"
#include "menu_audio.hpp"
#include "menu_audio_scope.hpp"
#include "record_name.hpp"
#include <memory>
#include <algorithm>
#include <cstdio>
#include <cwctype>
#include <cctype>
namespace turismo {
static ReplayBrowserResult replay_browser(Platform& platform,const std::filesystem::path& data,const std::filesystem::path& directory,const RaceReplay* recording,const BattleReplay* battle,const ReplayBrowserOptions& options){
    BattleInputScope input_scope(platform,battle!=nullptr);
    bool saving=recording || battle;
    SystemData system(data);PrimitiveRenderer renderer;MenuRenderer drawing(renderer,read_file(data/"GAMEFONT.DAT"));
    std::unique_ptr<MenuAudio> owned_audio;
    if(!options.audio){owned_audio=std::make_unique<MenuAudio>(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)));platform.clear_audio();}
    auto& audio=options.audio?*options.audio:*owned_audio;
    auto play_sound=[&](unsigned id){audio.play(id);if(options.play_sound)options.play_sound(id);};
    struct Cleanup {Platform& platform;bool owned;~Cleanup(){if(owned)platform.clear_audio();}} cleanup{platform,bool(owned_audio)};
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    std::vector<std::filesystem::path> files;
    auto extension_of=[](const std::filesystem::path& path){auto extension=path.extension().wstring();std::transform(extension.begin(),extension.end(),extension.begin(),::towlower);return extension;};
    if(std::filesystem::exists(directory))for(const auto& item:std::filesystem::directory_iterator(directory)){
        auto extension=extension_of(item.path());
        bool supported=extension==L".gtr"?battle==nullptr:extension==L".gtb" && recording==nullptr;
        if(item.is_regular_file() && supported)files.push_back(item.path());}
    std::sort(files.begin(),files.end());
    enum class Kind {New,File,Previous,Next,Back};struct Row {Kind kind;unsigned file;std::string title;};
    std::vector<Row> rows;std::vector<ScrollMenuItem> items;ScrollMenu menu{};unsigned page=0;
    auto rebuild=[&]{rows.clear();if(saving)rows.push_back({Kind::New,0,"New replay"});
        for(unsigned i=page*8;i<std::min<std::size_t>(files.size(),page*8+8);++i){auto title=files[i].stem().string();
            for(char& c:title)if(static_cast<unsigned char>(c)<32 || static_cast<unsigned char>(c)>126)c='?';
            if(title.size()>28)title=title.substr(0,25)+"...";rows.push_back({Kind::File,i,title});}
        if(page)rows.push_back({Kind::Previous,0,"Previous page"});if((page+1)*8<files.size())rows.push_back({Kind::Next,0,"Next page"});
        rows.push_back({Kind::Back,0,"Back"});items.resize(rows.size());
        for(unsigned i=0;i<rows.size();++i)items[i]={1,0,rows[i].title.data()};
        menu={static_cast<signed char>(rows.size()),0,static_cast<signed char>(std::min<std::size_t>(6,rows.size())),0,items.data(),1,18,3,1,0};};rebuild();
    bool confirmation=false,deleting=false;std::filesystem::path pending;std::string error,pending_title;unsigned choice=0;
    std::unique_ptr<RecordNameEntry> renaming;
    auto save=[&](bool replace){if(battle)write_battle_replay_file(pending,*battle,system,replace);else write_replay_file(pending,*recording,system,replace);};
    auto buttons_now=[&](unsigned player){auto pad=platform.pad(player);auto buttons=pad.buttons;if(pad.left_y<64)buttons|=Up;if(pad.left_y>192)buttons|=Down;return buttons;};
    std::array<std::uint16_t,2> previous{buttons_now(0),buttons_now(1)};std::array<std::array<unsigned,16>,2> repeat{};auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);if(!platform.poll())return {ReplayBrowserAction::Closed};
        ::PadState input{};
        for(unsigned player=0;player<(battle?2u:1u);++player){auto buttons=buttons_now(player);input.trig|=buttons&~previous[player];input.held|=buttons;previous[player]=buttons;
            for(unsigned i=0;i<16;++i){auto bit=1u<<i;auto& hold=repeat[player][i];if(!(buttons&bit)){hold=0;continue;}
                if(++hold==15)input.rep|=bit;else if(hold==20){hold=15;input.rep|=bit;}}}
        std::optional<ReplayBrowserResult> result;
        if(!error.empty()){if(input.trig&0xf000){play_sound(2);error.clear();}}
        else if(renaming){
            if(input.trig&Triangle){renaming.reset();play_sound(2);}
            else if(renaming->update(drawing,input.trig,input.rep,[&](int id){play_sound(id);})){try{
                std::string name(renaming->name());
                if(name.empty() || name.back()=='.' || name.back()==' ' || name.find_first_of("<>:\"/\\|?*")!=std::string::npos)
                    throw std::invalid_argument("Invalid filename");
                auto reserved=name.substr(0,name.find('.'));for(char& c:reserved)c=char(std::toupper(static_cast<unsigned char>(c)));
                if(reserved=="CON" || reserved=="PRN" || reserved=="AUX" || reserved=="NUL" ||
                    (reserved.size()==4 && (reserved.substr(0,3)=="COM" || reserved.substr(0,3)=="LPT") && reserved[3]>='1' && reserved[3]<='9'))
                    throw std::invalid_argument("Reserved filename");
                auto target=directory/(name+pending.extension().string());
                if(target!=pending){
                    if(std::filesystem::exists(target))throw std::runtime_error("Name already exists");
                    std::filesystem::rename(pending,target);
                    *std::find(files.begin(),files.end(),pending)=target;std::sort(files.begin(),files.end());
                }
                renaming.reset();rebuild();play_sound(4);
            }catch(const std::exception&){error="Name invalid or already used.";play_sound(6);}}
        }
        else if(confirmation){
            if((input.trig|input.rep)&(Up|Down)){choice^=1;play_sound(0);}
            if(input.trig&(Triangle|Square)){confirmation=false;play_sound(2);}
            else if(input.trig&(Cross|Circle)){
                if(choice==0){confirmation=false;play_sound(2);}
                else try{
                    if(deleting){
                        if(!std::filesystem::remove(pending))throw std::runtime_error("Replay no longer exists");
                        files.erase(std::remove(files.begin(),files.end(),pending),files.end());
                        page=std::min(page,files.empty()?0u:unsigned((files.size()-1)/8));
                        confirmation=false;rebuild();play_sound(4);
                    }else{save(true);play_sound(4);result=ReplayBrowserResult{ReplayBrowserAction::Saved,{},pending};}
                }catch(const std::exception&){error=deleting?"Could not delete replay.":"Could not save replay.";confirmation=false;play_sound(6);}
            }
        }else if((input.trig&Square) && rows[menu.selected].kind==Kind::File){
            auto row=rows[menu.selected];pending=files[row.file];auto name=pending.stem().string();
            for(char& c:name)if(static_cast<unsigned char>(c)<32 || static_cast<unsigned char>(c)>126)c='?';
            renaming=std::make_unique<RecordNameEntry>(data,true,name.substr(0,31),true);play_sound(4);
        }else{
            int selected=drawing.poll(menu,input,[&](int id){play_sound(id);});
            if(selected==-2){play_sound(2);result=ReplayBrowserResult{ReplayBrowserAction::Back};}
            else if(selected>=0){auto row=rows[selected];
                if(row.kind==Kind::Back){play_sound(2);result=ReplayBrowserResult{ReplayBrowserAction::Back};}
                else if(row.kind==Kind::Previous || row.kind==Kind::Next){page+=row.kind==Kind::Next?1:-1;rebuild();play_sound(0);}
                else if((input.held&0xc00)==0xc00){
                    if(row.kind==Kind::File){pending=files[row.file];pending_title=row.title;deleting=true;confirmation=true;choice=0;play_sound(4);}
                    else play_sound(6);
                }
                else if(row.kind==Kind::New){try{
                    unsigned index=1;do{char name[40];std::snprintf(name,sizeof(name),battle?"Battle %04u.gtb":"Replay %04u.gtr",index++);pending=directory/name;}while(std::filesystem::exists(pending));
                    save(false);play_sound(4);result=ReplayBrowserResult{ReplayBrowserAction::Saved,{},pending};
                }catch(const std::exception&){error="Could not save replay.";play_sound(6);}}
                else if(saving){pending=files[row.file];pending_title=row.title;deleting=false;confirmation=true;choice=0;play_sound(4);}
                else if(extension_of(files[row.file])==L".gtb"){
                    if(options.ghost_course){error="Wrong course or race mode.";play_sound(6);}
                    else try{auto loaded=read_battle_replay_file(files[row.file],system);play_sound(4);
                        result=ReplayBrowserResult{ReplayBrowserAction::Loaded,{},files[row.file],std::move(loaded)};}
                        catch(const std::exception&){error="Cannot load this replay.";play_sound(6);}
                }else try{auto replay=read_replay_file(files[row.file],system);
                    if(options.ghost_course && (replay.garage_settings.has_value()!=options.simulation_ghost || replay.request.selection.mode!=1 || replay.request.course_id!=*options.ghost_course)){
                        error="Wrong course or race mode.";play_sound(6);
                    }else if(options.ghost_course && !replay.total_ms){
                        error="This run was not completed.";play_sound(6);
                    }else {play_sound(4);result=ReplayBrowserResult{ReplayBrowserAction::Loaded,std::move(replay),files[row.file]};}}
                    catch(const std::exception&){error="Cannot load this replay.";play_sound(6);}
            }
        }
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);
        if(!confirmation && !renaming && error.empty())drawing.draw(menu,32,65,255,frame);
        auto text=[&](unsigned font,int x,int y,const std::string& value,unsigned color=0x808080){drawing.font.draw(font,x,y,value,color,false);};
        std::string title=saving?"Save Replay":options.ghost_course?"Load Ghost":"Load Replay";if(!renaming)text(3,(320-drawing.font.width(3,title))/2,17,title);
        if(!error.empty()){text(2,32,100,error);text(1,32,125,"Press confirm or cancel to return");}
        else if(renaming){renaming->draw(drawing,frame,"Rename Replay");text(1,32,221,"START: Done   Triangle: Cancel");}
        else if(confirmation){text(2,32,78,deleting?"Delete this replay?":"Overwrite this replay?");text(1,32,100,pending_title);text(2,48,128,"Cancel",choice==0?0x80ffff:0x606060);text(2,48,152,deleting?"Delete":"Overwrite",choice==1?0x80ffff:0x606060);}
        else {if(files.empty() && !saving)text(2,32,45,"No saved replays");text(1,32,189,"Square: Rename replay");text(1,32,205,"L1 + R1 + Confirm: Delete replay");text(1,32,221,"UP/DOWN: Select   X: Confirm   Triangle: Back");}
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        pump_menu_music(platform,options.music,static_cast<unsigned>(pcm.size()/2),frame,options.observe_music);
        platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};
        if(options.observe)options.observe(frame,menu.selected,confirmation,shown());
        if(result)return std::move(*result);
        if(options.max_frames && frame>=options.max_frames)return {ReplayBrowserAction::FrameLimit};
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
ReplayBrowserResult run_replay_browser(Platform& platform,const std::filesystem::path& data,const std::filesystem::path& directory,const RaceReplay* recording,const ReplayBrowserOptions& options){
    return replay_browser(platform,data,directory,recording,nullptr,options);
}
ReplayBrowserResult run_battle_replay_browser(Platform& platform,const std::filesystem::path& data,const std::filesystem::path& directory,const BattleReplay& recording,const ReplayBrowserOptions& options){
    return replay_browser(platform,data,directory,nullptr,&recording,options);
}
}
