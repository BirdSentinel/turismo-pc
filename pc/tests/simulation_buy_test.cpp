#include "simulation_screen.hpp"
#include "simulation_state.hpp"
#include "save_game.hpp"
#include <queue>
#include <set>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
void key(SDL_Scancode code,bool down){SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;event.key.scancode=code;event.key.down=down;check(SDL_PushEvent(&event),"Key injection");}
SDL_Scancode direction_to(const SimulationLayout& layout,const SimulationNavigation& nav,std::string_view target){
    auto rects=nav.rectangles();std::queue<std::pair<int,SDL_Scancode>> queue;std::set<int> visited;queue.push({nav.focused(),SDL_SCANCODE_UNKNOWN});visited.insert(nav.focused());
    while(!queue.empty()){auto [index,first]=queue.front();queue.pop();check(index>=0,"Missing focus");auto r=rects[index];
        for(auto [dir,key]:{std::pair{8u,SDL_SCANCODE_UP},std::pair{2u,SDL_SCANCODE_DOWN},std::pair{4u,SDL_SCANCODE_LEFT},std::pair{6u,SDL_SCANCODE_RIGHT}}){
            SimulationNavigation probe;probe.set_rectangles(rects);probe.point(r.x+r.w/2,r.y+r.h/2);auto next=probe.navigate(dir);if(next<0)continue;auto move=first==SDL_SCANCODE_UNKNOWN?key:first;
            if(layout.link_at(probe.target_x(),probe.target_y())==target)return move;if(visited.insert(next).second)queue.push({next,move});
        }
    }throw std::runtime_error("Purchase command unreachable: "+std::string(target));
}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");Platform platform;SimulationResources resources(argv[1]);CarDatabase database{std::filesystem::path(argv[1])};SystemData system{std::filesystem::path(argv[1])};SimulationDealer dealer(argv[1],database,system);
    std::filesystem::create_directories(argv[2]);
    for(unsigned scenario=0;scenario<5;++scenario){
        Bytes state(46048);SimulationState game(state);game.enter();
        if(scenario==2)game.buy_car(database,1,0,100);
        if(scenario==4)for(unsigned i=0;i<100;++i)game.buy_car(database,1,0,100);
        if(scenario==3)for(unsigned i=68;i<72;++i)state[i]=0;
        auto before=state;auto initial_count=game.car_count(),initial_credits=game.credits();auto offer=dealer.cars('t',3,game.day()).front();auto offered=dealer.settings(offer);
        bool confirmed=false,submitted=false,done=false,saw_result=false,saw_change=false;SDL_Scancode scheduled=SDL_SCANCODE_UNKNOWN,held=SDL_SCANCODE_UNKNOWN;
        SimulationScreenOptions options;options.initial_page="toyota-used-buy.htm";options.game=&game;options.fast=true;options.max_frames=160;
        options.before_frame=[&](unsigned frame){if(held!=SDL_SCANCODE_UNKNOWN){key(held,false);held=SDL_SCANCODE_UNKNOWN;return;}if(frame==2)scheduled=SDL_SCANCODE_X;if(scheduled!=SDL_SCANCODE_UNKNOWN){held=scheduled;scheduled=SDL_SCANCODE_UNKNOWN;key(held,true);}};
        options.observe=[&](unsigned,std::string_view page,const SimulationNavigation& nav,const Image&){
            if(done)return;std::string target;
            if(page=="toyota-used-info.htm"){
                if(submitted){done=true;return;}target="CARINFO_BUY";
            }else if(page=="buy-confirm.htm"){
                check(state==before,"Confirmation changed save before acceptance");if(!confirmed && scenario==1)platform.save_frame(std::filesystem::path(argv[2])/"buy-confirm.bmp");confirmed=true;target=scenario==0?"CANCEL":"BUY_OK";
            }else if(page=="buy.htm"){
                check(scenario==1,"Wrong first-car purchase result");saw_result=true;target="OK";platform.save_frame(std::filesystem::path(argv[2])/"buy-first-car.bmp");
            }else if(page=="buy-car-conf.htm"){
                check(scenario==2 && game.current_car()==0,"Second purchase prematurely changed driving car");saw_result=true;target="BUY_CHANGE_OK";
            }else if(page=="change.htm"){check(scenario==2 && game.current_car()==1,"Purchase switch failed");saw_change=true;target="OK";
            }else if(page=="more-money.htm"){check(scenario==3 && state==before,"Insufficient credit changed save");saw_result=true;target="POOR_OK";
            }else if(page=="more-land.htm"){check(scenario==4 && state==before,"Full garage changed save");saw_result=true;target="LAND_OK";}
            if(target.empty() || held!=SDL_SCANCODE_UNKNOWN || scheduled!=SDL_SCANCODE_UNKNOWN || nav.gliding())return;
            SimulationLayout layout(resources.page(page));if(layout.link_at(nav.target_x(),nav.target_y())==target){scheduled=SDL_SCANCODE_X;if(page=="buy-confirm.htm")submitted=true;}else scheduled=direction_to(layout,nav,target);
        };
        check(run_simulation_screen(platform,argv[1],options)==SimulationScreenAction::FrameLimit && confirmed && done,"Purchase flow did not finish");
        if(scenario==0 || scenario>=3)check(state==before,"Failed/cancelled purchase mutated save");
        else{
            check(saw_result && game.car_count()==initial_count+1 && game.credits()==(initial_credits*100-offer.price_cents)/100,"Incorrect purchase count/price");
            auto bought=game.car(initial_count);check(bought[0]==offered[0] && bought[1]==offered[1] && game.car_price(initial_count)==offer.price_cents,"Purchased wrong model/paint/price");
            check(game.current_car()==int(initial_count) && (scenario==1 || saw_change),"Purchased-car selection wrong");
            auto saved=pack_game_save(state);Bytes loaded(46048);unpack_game_save(loaded,saved);check(SimulationState(loaded).car(initial_count)==bought,"Purchased car did not persist");
        }
    }
    std::set<std::string> makers;
    for(unsigned special=0;special<2;++special)for(const auto& origin:resources.names()){
        auto maker=origin.substr(0,origin.find_first_of("-."));
        const std::pair<std::string_view,std::string_view> special_models[]={{"toyota","tsplr"},{"nissan","nl33r"},{"honda","hnslr"},{"subaru","sipxr"},{"mazda","afn7r"},{"mitsubishi","mgtlr"}};
        std::string special_code;for(auto [brand,code]:special_models)if(maker==brand)special_code=code;
        if((special?(special_code.empty() || origin!=maker+".htm"):origin.find("-new")==std::string::npos) || !resources.has_image(resources.page(origin).background))continue;
        auto coverage=maker+(special?"-special":"");if(makers.contains(coverage))continue;
        SimulationLayout source(resources.page(origin));std::string command;
        for(const auto& area:source.links)if(area.target.starts_with("CC") && area.target.size()==7){command=area.target;break;}
        if(special)for(const auto& area:source.links){auto link=area.target;for(auto& c:link)if(c>='A' && c<='Z')c+=32;if(link==maker+"-special.htm"){command=area.target;break;}}
        if(command.empty())continue;
        std::string expected_code=special?special_code:command.substr(2);for(auto& c:expected_code)if(c>='A' && c<='Z')c+=32;
        unsigned color_count=system.car_colors.at(system.car_index(expected_code))[0],color_commands=0;
        Bytes state(46048);SimulationState game(state);game.enter();for(unsigned i=0;i<4;++i)state[68+i]=(1000000u>>(i*8))&255;auto before=state;
        bool opened=false,returned=false,purchased=false;SDL_Scancode scheduled=SDL_SCANCODE_UNKNOWN,held=SDL_SCANCODE_UNKNOWN;
        SimulationScreenOptions options;options.initial_page=origin;options.game=&game;options.fast=true;options.max_frames=240;
        options.before_frame=[&](unsigned){if(held!=SDL_SCANCODE_UNKNOWN){key(held,false);held=SDL_SCANCODE_UNKNOWN;return;}if(scheduled!=SDL_SCANCODE_UNKNOWN){held=scheduled;scheduled=SDL_SCANCODE_UNKNOWN;key(held,true);}};
        options.observe=[&](unsigned,std::string_view page,const SimulationNavigation& nav,const Image&){
            if(returned)return;std::string target;
            if(page==maker+(special?"-special.htm":"-new-info.htm")){opened=true;target=purchased?"CARINFO_BACK":(!special && color_commands<color_count+1)?"CARINFO_COLOR_NEXT":"CARINFO_BUY";if(maker=="toyota")platform.save_frame(std::filesystem::path(argv[2])/(special?"special-car-offer.bmp":"new-car-offer.bmp"));}
            else if(page=="buy-confirm.htm"){check(state==before,"New purchase changed state before confirmation");target="BUY_OK";}
            else if(page=="buy.htm"){purchased=true;target="OK";}
            else if(page==origin){if(opened){returned=true;return;}target=command;}
            if(target.empty() || held!=SDL_SCANCODE_UNKNOWN || scheduled!=SDL_SCANCODE_UNKNOWN || nav.gliding())return;
            if(special && target=="CARINFO_BACK"){scheduled=SDL_SCANCODE_V;return;}
            SimulationLayout layout(resources.page(page));scheduled=layout.link_at(nav.target_x(),nav.target_y())==target?SDL_SCANCODE_X:direction_to(layout,nav,target);
            if(scheduled==SDL_SCANCODE_X && target=="CARINFO_COLOR_NEXT")++color_commands;
        };
        run_simulation_screen(platform,argv[1],options);
        check(opened && returned && purchased && game.car_count()==1 && game.current_car()==0,"New showroom purchase/back failed");
        auto bought=game.car(0);auto base=database.row(13,(bought[0]|(unsigned(bought[1])<<8))&4095);std::string code(reinterpret_cast<const char*>(base.data()),5);if(bought[34]|bought[35])code[4]='r';
        check(code==expected_code,"Showroom bought wrong model");
        for(unsigned id=1;id<=database.row_count(13);++id){auto row=database.row(13,id);if(std::string_view(reinterpret_cast<const char*>(row.data()),5)==expected_code){base=row;break;}}
        unsigned price=0;for(unsigned i=0;i<4;++i)price|=unsigned(base[388+i])<<(i*8);
        check(game.car_price(0)==price && game.credits()==(100000000u-price)/100 && (bought[1]>>4)==(!special && color_count>1?1u:0u),"Showroom price/selected paint mismatch");
        Bytes loaded(46048);unpack_game_save(loaded,pack_game_save(state));check(SimulationState(loaded).car(0)==bought,"New purchase save roundtrip");
        makers.insert(coverage);std::cout<<origin<<": "<<command<<" purchase/back passed\n";
    }
    check(makers.size()==16,"New and special showroom maker coverage");
    std::cout<<"PASS: purchase scenarios and all ten new-car showrooms\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
