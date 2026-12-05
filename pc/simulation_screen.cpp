#include "simulation_screen.hpp"
#include "gpu.hpp"
#include "simulation_audio.hpp"
#include "simulation_font.hpp"
#include "simulation_state.hpp"
#include "simulation_list.hpp"
#include "simulation_logo.hpp"
#include "system_data.hpp"
#include "simulation_car_stats.hpp"
#include "simulation_preview.hpp"
#include "simulation_spec.hpp"
#include "simulation_parts.hpp"
#include "simulation_shop.hpp"
#include "simulation_courses.hpp"
#include "simulation_trade_screen.hpp"
#include "memory_card_simulation.hpp"
#include "simulation_music.hpp"
#include <optional>
#include <cstdio>
#include <algorithm>
#include <stdexcept>
namespace turismo {
namespace {
#include "generated/native/simulation_part_labels.hpp"
std::string lower(std::string_view value){std::string s(value);for(auto& c:s)if(c>='A' && c<='Z')c+=32;return s;}
unsigned read32(std::span<const std::uint8_t> b,unsigned at){
    if(at>b.size() || b.size()-at<4)throw std::invalid_argument("Truncated system icon TIM");
    unsigned v=0;for(unsigned i=0;i<4;++i)v|=unsigned(b[at+i])<<(i*8);return v;
}
// Page id/subkind pairs from g_gtmenu_html_page_table used by the overlays.
struct SimulationPageKind {unsigned id=0,sub=0;};
SimulationPageKind simulation_page_kind(std::string_view name){
    static constexpr std::pair<std::string_view,SimulationPageKind> pages[]={
        {"license-b.htm",{9,0}},{"license-a.htm",{10,0}},{"license-ia.htm",{11,0}},{"gtf-gt.htm",{13,0}},
        {"gtf-gt-s.htm",{14,54}},{"gtf-gt-c.htm",{15,55}},{"gtf-gt-g.htm",{16,55}},{"gtf-gt-w.htm",{17,56}},
        {"gtf-special.htm",{18,52}},{"gtf-special2.htm",{19,52}},{"gtf-hifi.htm",{39,53}},
        {"gtf-special-n.htm",{20,55}},{"gtf-special-t.htm",{21,56}},{"gtf-special-l.htm",{22,54}},{"gtf-special-ff.htm",{23,54}},
        {"gtf-special-fr.htm",{24,54}},{"gtf-special-4.htm",{25,54}},{"gtf-special-mega.htm",{26,55}},{"gtf-special-ja.htm",{27,55}},
        {"gtf-special-jb.htm",{28,55}},{"gtf-special-ba.htm",{29,55}},{"gtf-special-300k.htm",{30,56}},{"gtf-special-11.htm",{31,56}},
        {"gtf-special-112.htm",{32,56}},{"gtf-tt.htm",{44,51}},{"gtf-tt2.htm",{45,51}}};
    for(auto [page,kind]:pages)if(page==name)return kind;
    // Every new-car dealer page (MAKER-NEW.HTM / MAKER-NEW2.HTM) has subkind 50.
    if(name.ends_with("-new.htm") || name.ends_with("-new2.htm"))return {0,50};
    return {};
}
// page_widgets_draw skips credits/day/car on these page ids (map, option,
// course detail pages, confirm notices, title/game mode, car information).
bool simulation_page_hides_status(std::string_view name){
    auto kind=simulation_page_kind(name);
    if((kind.id>=14 && kind.id<=17) || (kind.id>=20 && kind.id<=32))return true;
    static constexpr std::string_view pages[]={"map.htm","option.htm","title.htm","gamemode.htm","carinfo.htm",
        "gtf-spot-autum.htm","gtf-spot-high.htm","gtf-spot-grand.htm","gtf-spot-trial.htm","gtf-spot-deep.htm",
        "test-400.htm","test-1000.htm","test-max.htm",
        // confirm_open pages (page id 658).
        "buy-confirm.htm","buy-parts-conf2.htm","sell-confirm.htm","change.htm","machine.htm","need-b.htm","need-a.htm",
        "need-ia.htm","get-license.htm","reguration.htm","save-complete.htm","more-money.htm","need-champ.htm","need-ja.htm",
        "need-jb.htm","need-ba.htm","need-normal.htm","need-ff.htm","need-fr.htm","need-4wd.htm","need-lightweight.htm","false-racing.htm",
        // Follow-up pages of those dialogs (confirm_draw keeps page id 658) and Memory Card Battle (46).
        "buy.htm","buy-car-conf.htm","buy-parts-conf.htm","already.htm","alreadyofrace.htm","more-land.htm","needst1.htm",
        "needst2.htm","needst3.htm","noparts.htm","puton.htm","puton2.htm","puton-confirm.htm","sell.htm","savedone.htm","vs.htm","vs-course.htm"};
    return std::find(std::begin(pages),std::end(pages),name)!=std::end(pages);
}
// US format_lap_time_us.
std::string simulation_lap_time(std::uint32_t time){
    if(time==0 || time==0xffffffffu)return "--:--:---";
    if(time>35999999)time=35999999;
    unsigned ms=time%1000,sec=time/1000%60,min=time/60000%60,hr=time/3600000;char text[24];
    if(hr==0)std::snprintf(text,sizeof(text),"%2u:%02u:%03u",min,sec,ms);
    else std::snprintf(text,sizeof(text),"%u-%02u'%02u\"%u",hr,min,sec,ms/100);
    return text;
}
Bytes cursor_tim(SimulationResources& resources){
    auto icons=resources.image_bytes("system.tim");std::size_t at=0;
    // US menu_icons.c: index 18, 32x32, CLUT (640,480), texture (984,384).
    for(unsigned i=0;i<=18;++i){auto bytes=std::span(icons).subspan(at);
        if(read32(bytes,0)!=16 || read32(bytes,4)!=8)throw std::invalid_argument("Unexpected system icon TIM format");
        auto clut=read32(bytes,8);if(clut<12 || clut>bytes.size()-8)throw std::invalid_argument("Invalid icon palette bounds");
        auto pixels=read32(bytes,8+clut);auto size=std::uint64_t(8)+clut+pixels;
        if(pixels<12 || size>bytes.size())throw std::invalid_argument("Invalid icon pixels bounds");
        if(i==18)return Bytes(bytes.begin(),bytes.begin()+size);at+=size;
    }throw std::logic_error("Cursor icon absent");
}
}
SimulationScreenAction run_simulation_screen(Platform& platform,const std::filesystem::path& data,const SimulationScreenOptions& options){
    SimulationResources resources(data);PrimitiveRenderer renderer;SimulationFont font(renderer);
    CarDatabase database(data);
    SystemData system(data);
    std::optional<SimulationPreview> preview;
    std::optional<SimulationDealer> dealer;
    std::vector<SimulationCarOffer> offers;
    bool dealer_list=false;
    auto notices=Archive(read_file(data/"MESSAGES.DAT")).extract(12);
    auto notice_text=[&](unsigned at){if(at>=notices.size())throw std::invalid_argument("Missing Simulation label");auto end=std::find(notices.begin()+at,notices.end(),0);if(end==notices.end())throw std::invalid_argument("Unterminated Simulation label");return std::string(reinterpret_cast<const char*>(notices.data()+at),std::size_t(end-notices.begin()-at));};
    if(notices.size()<152 || std::string_view(reinterpret_cast<const char*>(notices.data()+144),8)!=std::string_view("Day %4d\0",8))
        throw std::invalid_argument("Unexpected US Simulation day format");
    renderer.upload_tim(cursor_tim(resources),640|(480<<16),984|(384<<16));
    SimulationLogo logo(renderer,resources);
    const std::uint32_t clip=0xe4000000u|639|(479<<10);renderer.submit({&clip,1});
    SimulationAudio audio(InstrumentSoundBank(resources.image_bytes("gt.ins")));audio.observe_play=options.observe_effect;
    SimulationMusic music(resources);
    platform.clear_audio();struct Cleanup{Platform& platform;~Cleanup(){platform.clear_audio();}} cleanup{platform};
    SimulationPage page;SimulationLayout layout(page);SimulationNavigation nav;std::string name;
    std::optional<SimulationList> garage;
    std::optional<unsigned> inspected_car;
    std::optional<SimulationCarOffer> inspected_offer;
    bool showroom_offer=false;
    CarSettings offered_car{};std::string offer_origin,offer_page;unsigned offer_index=0;
    auto has_car=[&]{return inspected_offer.has_value() || (inspected_car.has_value() && options.game);};
    auto viewed_car=[&]{return inspected_offer?offered_car:options.game->car(*inspected_car);};
    auto detail_page=[&]{return inspected_offer?offer_page:std::string("garage-car.htm");};
    auto on_detail=[&]{return name=="garage-car.htm" || (inspected_offer && name==offer_page);};
    std::optional<CarSettings> stats_settings;
    SimulationCarStats stats;
    std::optional<SimulationSpec> specification_page;
    std::optional<SimulationFittedParts> fitted_parts;
    std::optional<SimulationShopPage> shop_page;
    std::optional<std::pair<unsigned,unsigned>> shop_power;
    bool info_active=false;
    bool purchase_dialog=false;std::string event_notice_origin;
    std::string machine_origin;
    unsigned wash_frames=0;int wash_spin=5,wash_dirt=0,wash_dirt_step=0;
    std::string sale_origin;std::optional<CarSettings> sale_car;unsigned sale_maker=0;
    auto sale_dealer=[](std::string_view page)->unsigned{
        constexpr const char* names[]={"toyota","nissan","mazda","subaru","mitsubishi","honda","aston","chevrolet","tvr","chrysler"};
        for(unsigned i=0;i<10;++i)if(page==std::string(names[i])+"-used-sell.htm")return i+1;return 0;
    };
    bool part_dialog=false,part_power_diff=false;
    SimulationPartOffer pending_part{};std::string part_origin,part_subject;
    std::pair<unsigned,unsigned> part_power{};
    bool shop_owned=false;
    std::optional<CarSettings> racing_preview;
    unsigned racing_color=0,pending_racing_color=0;
    std::optional<unsigned> purchased_slot;
    int bar_shade=127,bar_step=1;
    std::vector<std::uint16_t> background;
    auto open=[&](std::string_view target){
        // Stage resources so malformed/missing pages do not destroy the live screen.
        auto next=resources.page(target);auto image=resources.background(next.background);
        auto layout_options=options.layout;if(inspected_offer)layout_options.hide_car_spec=true;
        SimulationLayout next_layout(next,layout_options);auto rects=next_layout.navigation();
        std::vector<std::uint16_t> pixels;pixels.reserve(image.pixels.size());
        for(auto p:image.pixels)pixels.push_back(((p>>19)&31)|((p>>6)&992)|((p<<7)&31744));
        bool return_from_car=name=="garage-car.htm";
        bool entry=name.empty();
        auto x=nav.target_x(),y=nav.target_y();name=lower(target);page=std::move(next);layout=std::move(next_layout);background=std::move(pixels);
        music.page(name,entry);
        nav.set_rectangles(rects);nav.nearest(x,y);
        garage.reset();offers.clear();dealer_list=false;
        shop_page=simulation_shop_page(database,options.game && options.game->current_car()>=0?options.game->car(options.game->current_car()):CarSettings{},name);
        if(name=="wash.htm"){wash_frames=0;wash_spin=5;wash_dirt=0;
            if(options.game && options.game->current_car()>=0){auto car=options.game->car(options.game->current_car());wash_dirt=car[90]|(unsigned(car[91])<<8);}
            wash_dirt_step=wash_dirt/225;}
        shop_power.reset();
        racing_preview.reset();racing_color=0;
        if(shop_page && shop_page->offer && shop_page->kind==25){racing_preview=simulation_part_preview(database,options.game->car(options.game->current_car()),*shop_page->offer);(*racing_preview)[1]&=15;}
        shop_owned=false;
        if(shop_page && shop_page->offer){auto offer=*shop_page->offer;auto car=options.game->car(options.game->current_car());
            auto word=[&](unsigned at){return unsigned(car[at])|(unsigned(car[at+1])<<8);};
            bool permanent=offer.type==15 || offer.type==21 || offer.type==28 || offer.type==30 || offer.type==25;
            bool fitted=word((offer.type-13)*2)!=0;
            if(offer.type==25)fitted=word(24)?database.row(25,word(24))[1]>=database.row(25,offer.id)[1]:word(34)!=0;
            shop_owned=options.game->owns_part(database,offer.type,offer.id) && (!permanent || fitted);
        }
        if(shop_page && shop_page->offer && shop_page->kind>=26 && shop_page->kind<=41){
            auto car=options.game->car(options.game->current_car());auto after=simulation_part_preview(database,car,*shop_page->offer);
            shop_power=std::pair{unsigned(simulation_car_stats(database,car).peak_power)*1000/1014,unsigned(simulation_car_stats(database,after).peak_power)*1000/1014};
        }
        if(options.game)for(const auto& widget:layout.widgets)if(widget.type==11){
            auto c=widget.area.coordinates;garage.emplace();
            garage->reset({std::uint16_t(c[0]),std::uint16_t(c[1]),std::uint16_t(c[2]-c[0]),std::uint16_t(c[3]-c[1])},options.game->car_count(),return_from_car && inspected_car?int(*inspected_car):options.game->current_car());break;
        }
        if(options.game && !garage)for(const auto& widget:layout.widgets)if(widget.type>=1 && widget.type<=10){
            if(!dealer)dealer.emplace(data,database,system);
            constexpr char makers[]="tnhsamlvdc";
            unsigned type=name.find("-used-")!=std::string::npos?3:name.find("-special")!=std::string::npos?1:0;
            offers=dealer->cars(makers[widget.type-1],type,options.game->day());dealer_list=true;
            auto c=widget.area.coordinates;garage.emplace();garage->reset({std::uint16_t(c[0]),std::uint16_t(c[1]),std::uint16_t(c[2]-c[0]),std::uint16_t(c[3]-c[1])},unsigned(offers.size()),name==offer_origin?offer_index:0);break;
        }
    };
    nav.point(320,154); // Original US init_input pointer position.
    open(options.initial_page);
    // Original GTMENU SAVE/LOAD pages (save_load_state_machine.c) over the cards.
    std::optional<SimulationSaveLoad> save_load;
    if(options.memory_cards && options.game){
        SimulationSaveLoadHooks hooks;
        hooks.open_page=[&](std::string_view page){open(page);};
        hooks.play_sound=[&](int id){audio.play(id);};
        hooks.text_width=[&](const char* text){return font.width(0,text);};
        hooks.draw_text=[&](int x,int y,const char* text,unsigned color){font.draw(0,x,y,text,color);};
        hooks.loaded=options.game_loaded;
        hooks.checking_text=notice_text(116); // g_gtmenu_us_loc_mc_checking_str
        save_load.emplace(*options.memory_cards,options.game->save_data(),renderer,std::move(hooks));
    }
    auto buttons_now=[&]{auto p=platform.pad();auto b=p.buttons;if(p.left_x<64)b|=Left;if(p.left_x>192)b|=Right;if(p.left_y<64)b|=Up;if(p.left_y>192)b|=Down;return b;};
    auto previous=buttons_now();std::array<unsigned,16> repeat{};auto deadline=SDL_GetTicksNS();int shade=127,pulse=1;
    int pulse_level=100,pulse_direction=-1;unsigned badge_blink=0; // US pulse_box default state, event badge timer
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);if(!platform.poll())return SimulationScreenAction::Closed;
        auto buttons=buttons_now();unsigned trigger=buttons&~previous,keys=trigger;previous=buttons;
        for(unsigned i=0;i<16;++i){if(!(buttons&(1u<<i)))repeat[i]=0;else if(++repeat[i]==15)keys|=1u<<i;else if(repeat[i]==20){repeat[i]=15;keys|=1u<<i;}}
        nav.tick();std::string target;
        bool list_input=garage && garage->active();
        bool card_pages=save_load && save_load->active();
        if(card_pages)save_load->press(trigger);
        else if(list_input){
            auto event=garage->input(keys);if(event.sound>=0)audio.play(event.sound);
            if(event.action==SimulationListAction::Back)target=page.back;
            if(event.action==SimulationListAction::Confirm){
                if(dealer_list){if(options.dealer_offer){options.dealer_offer(offers.at(garage->selected()));audio.play(5);garage->activate();}
                    else {showroom_offer=false;offer_index=garage->selected();inspected_offer=offers.at(offer_index);offered_car=dealer->settings(*inspected_offer);offer_origin=name;offer_page=name.substr(0,name.find("-used-"))+"-used-info.htm";target=offer_page;inspected_car.reset();}}
                else {audio.play(5);if(options.garage_car)options.garage_car(garage->selected());else{inspected_car=garage->selected();target="GARAGE-CAR.HTM";}}
            }
        }else{
            int dx=bool(keys&Right)-bool(keys&Left),dy=bool(keys&Up)-bool(keys&Down);
            if(dx || dy){nav.navigate(5+dx+3*dy);audio.play(0);}
            if((trigger&(Triangle|Square)) && !sale_origin.empty())target="CANCEL";
            else if((trigger&(Triangle|Square)) && name!="change.htm" && !purchase_dialog)target=info_active?"INFO_BACK":on_detail()?"CARINFO_BACK":(name=="car-spec.htm" || name=="car-spec2.htm")?"CARSPEC_BACK":page.back;
            else if(trigger&(Cross|Circle))target=layout.link_at(nav.target_x(),nav.target_y());
        }
        if(!target.empty()){
            if(!sale_origin.empty()){
                if(name=="sell-confirm.htm" && target=="SELL_OK"){
                    if(options.game->sell_current_car(database,sale_maker)){inspected_car.reset();inspected_offer.reset();open("sell.htm");audio.play(5);audio.play(10);}else audio.play(6);
                }else if(target=="OK" || target=="CANCEL"){
                    auto origin=sale_origin;sale_origin.clear();sale_car.reset();purchase_dialog=false;open(origin);audio.play(target=="CANCEL"?3:5);
                }else audio.play(6);
                target.clear();
            }
            if(target=="CAR_WASH" && name=="wash.htm" && options.game){
                auto result=options.game->wash_current_car();
                if(result==CarWash::Washed){wash_frames=225;wash_spin=400;audio.play(7);}
                else {audio.play(6);if(result==CarWash::InsufficientCredits){event_notice_origin=name;purchase_dialog=true;open("more-money.htm");}}
                target.clear();
            }
            if(target=="USED_SELL" && sale_dealer(name) && options.game){
                if(options.game->current_car()<0 || !options.game->car_price(options.game->current_car()))audio.play(6);
                else {sale_origin=name;sale_maker=sale_dealer(name);sale_car=options.game->car(options.game->current_car());purchase_dialog=true;open("sell-confirm.htm");audio.play(5);}
                target.clear();
            }
            if(!target.empty() && !event_notice_origin.empty()){
                auto origin=event_notice_origin;event_notice_origin.clear();purchase_dialog=false;open(origin);audio.play(3);target.clear();
            }
            if(part_dialog){
                if((name=="buy-confirm.htm" && target=="BUY_OK") || (name=="buy-parts-conf2.htm" && target=="DO_OK")){
                    bool direct=target=="DO_OK";auto result=options.game->buy_part(database,pending_part.type,pending_part.id,pending_racing_color);
                    std::string destination;
                    switch(result){
                    case PartPurchase::Stored:destination=direct?"puton2.htm":"buy-parts-conf.htm";break;
                    case PartPurchase::Installed:destination=direct?"puton2.htm":"buy.htm";break;
                    case PartPurchase::InsufficientCredits:destination="more-money.htm";break;
                    case PartPurchase::NeedWeightStage1:destination="needst1.htm";break;
                    case PartPurchase::NeedWeightStage2:destination="needst2.htm";break;
                    case PartPurchase::NeedWeightStage3:destination="needst3.htm";break;
                    case PartPurchase::RacingModified:destination="alreadyofrace.htm";break;
                    default:destination="already.htm";break;
                    }
                    part_power_diff=direct && int(result)<=1;open(destination);audio.play(int(result)<=1?5:6);if(int(result)<=1)audio.play(8);
                }else if(name=="buy-parts-conf.htm" && target=="BUY_PUTON_OK"){
                    if(options.game->fit_part(database,pending_part.type,pending_part.id)){part_power_diff=true;open("puton.htm");audio.play(5);}else audio.play(6);
                }else if(target=="OK" || target=="CANCEL" || target=="POOR_OK" || target=="ALREADY_OK" || target=="ALREADYOFRACE_OK" || target.starts_with("NEEDST")){
                    part_dialog=false;purchase_dialog=false;open(part_origin);audio.play(target=="CANCEL"?3:5);
                }else audio.play(6);
                target.clear();
            }
            if(target=="BUY" && shop_page){
                if(!shop_page->offer || shop_owned)audio.play(6);
                else {pending_part=*shop_page->offer;pending_racing_color=racing_color;part_origin=name;auto car=options.game->car(options.game->current_car());
                    part_subject=simulation_part_name(database,pending_part.type,pending_part.id,notices)+" / "+database.full_name(car);
                    auto after=simulation_part_preview(database,car,pending_part);
                    part_power={unsigned(simulation_car_stats(database,car).peak_power)*1000/1014,unsigned(simulation_car_stats(database,after).peak_power)*1000/1014};
                    auto kind=shop_page->kind;open((kind>=22 && kind<=25) || (kind>=33 && kind<=35)?"buy-parts-conf2.htm":"buy-confirm.htm");
                    part_dialog=true;purchase_dialog=true;part_power_diff=false;audio.play(5);
                }target.clear();
            }
            // special_car_command.c redirects these six page links to a model.
            std::string special_page;
            constexpr std::pair<std::string_view,std::string_view> special_cars[]={
                {"toyota-special.htm","tsplr"},{"nissan-special.htm","nl33r"},
                {"honda-special.htm","hnslr"},{"subaru-special.htm","sipxr"},
                {"mazda-special.htm","afn7r"},{"mitsubishi-special.htm","mgtlr"}};
            for(auto [page_name,code]:special_cars)if(lower(target)==page_name){special_page=page_name;target="CC"+std::string(code);break;}
            if(target.empty()){}
            else if(target.size()==7 && target.starts_with("CC") && options.game){
                auto code=lower(std::string_view(target).substr(2));unsigned id=0;
                for(unsigned i=1;i<=database.row_count(13);++i){auto row=database.row(13,i);if(std::string_view(reinterpret_cast<const char*>(row.data()),5)==code){id=i;break;}}
                if(id && std::find(system.car_codes.begin(),system.car_codes.end(),code)!=system.car_codes.end()){
                    auto origin=name;auto destination=special_page.empty()?name.substr(0,name.find_first_of("-."))+(name.find("-new")!=std::string::npos?"-new-info.htm":"-special.htm"):special_page;
                    if(resources.has_image(resources.page(destination).background)){
                        if(!dealer)dealer.emplace(data,database,system);
                        auto base=database.row(13,id);auto price=read32(base,388);
                        showroom_offer=true;inspected_offer=SimulationCarOffer{id,0,price,price==0};offered_car={};offered_car[0]=id&255;offered_car[1]=id>>8;
                        offer_origin=origin;offer_page=destination;inspected_car.reset();open(destination);audio.play(5);
                    }else audio.play(6);
                }else audio.play(6);
            }
            else if(target=="CARINFO_COLOR_NEXT" && racing_preview){racing_color^=1;(*racing_preview)[1]=((*racing_preview)[1]&15)|(racing_color<<4);audio.play(5);}
            else if(target=="CARINFO_COLOR_NEXT" && inspected_offer && showroom_offer && on_detail()){
                auto base=database.row(13,inspected_offer->base_id);
                auto model=system.car_index(std::string(reinterpret_cast<const char*>(base.data()),5));
                unsigned count=system.car_colors.at(model)[0];
                if(count>=2){unsigned color=((offered_car[1]>>4)+1)%count;offered_car[1]=(offered_car[1]&15)|(color<<4);audio.play(5);}else audio.play(6);
            }
            else if(target=="CARINFO_BUY" && inspected_offer && on_detail()){
                if(inspected_offer->not_for_sale)audio.play(6);
                else {open("buy-confirm.htm");purchase_dialog=true;purchased_slot.reset();audio.play(5);}
            }
            else if(purchase_dialog && name=="buy-confirm.htm" && target=="BUY_OK" && inspected_offer && options.game){
                auto result=options.game->buy_car(database,dealer->purchase_template(*inspected_offer),offered_car[1]>>4,inspected_offer->price_cents);
                if(result==CarPurchase::InsufficientCredits){open("more-money.htm");audio.play(6);}
                else if(result==CarPurchase::GarageFull){open("more-land.htm");audio.play(6);}
                else {purchased_slot=options.game->car_count()-1;open(result==CarPurchase::SelectedFirstCar?"buy.htm":"buy-car-conf.htm");audio.play(5);audio.play(8);}
            }
            else if(purchase_dialog && name=="buy-car-conf.htm" && target=="BUY_CHANGE_OK" && purchased_slot && options.game){options.game->select_car(*purchased_slot);open("change.htm");audio.play(5);}
            else if(purchase_dialog && (target=="OK" || target=="CANCEL" || target=="POOR_OK" || target=="LAND_OK")){open(detail_page());purchase_dialog=false;audio.play(target=="OK"?5:3);}
            else if(target=="CARINFO_BACK" && has_car()){auto back=inspected_offer?offer_origin:std::string("garage.htm");inspected_offer.reset();open(back);audio.play(5);}
            else if(target=="CARINFO_MORE" && has_car()){
                auto car=viewed_car();auto base=database.row(13,(car[0]|(unsigned(car[1])<<8))&4095);
                std::string code(reinterpret_cast<const char*>(base.data()),5);auto info="ci"+code+".htm";
                if(code[4]!='r' && code[1]!='-' && std::find(resources.names().begin(),resources.names().end(),info)!=resources.names().end() && resources.has_image(resources.page(info).background)){open(info);info_active=true;audio.play(5);}else audio.play(6);
            }
            else if(target=="INFO_BACK" && info_active){open(detail_page());info_active=false;audio.play(3);}
            else if(target=="CARINFO_SPEC" && has_car()){
                specification_page.emplace(database,viewed_car(),notices,!inspected_offer);open("car-spec.htm");audio.play(5);
            }
            else if(target=="CARSPEC_BACK" && has_car()){open(detail_page());audio.play(3);}
            else if(target=="CARSPEC_2" && inspected_car && options.game){fitted_parts.emplace(database,options.game->car(*inspected_car),notices);open("car-spec2.htm");audio.play(5);}
            else if(target=="CARSPEC_1" && specification_page){open("car-spec.htm");audio.play(5);}
            else if(target=="CARINFO_CHANGE" && inspected_car && options.game){
                options.game->select_car(*inspected_car,&database);open("change.htm");audio.play(5);
            }
            else if(name=="change.htm" && (target=="OK" || target=="CANCEL")){open("garage-car.htm");audio.play(target=="OK"?5:3);}
            else if((target=="LIST_MODE2" || target=="LIST_MODE1") && garage){audio.play(garage->activate()?5:6);}
            else if(target=="MACHINE_OK" && !machine_origin.empty()){
                auto origin=machine_origin;machine_origin.clear();purchase_dialog=false;open(origin);audio.play(3);
            }
            else if(auto course=simulation_course_command(target);course && options.game){
                if(options.game->current_car()<0){machine_origin=name;open("machine.htm");purchase_dialog=true;audio.play(6);}
                else if(options.time_trial){
                    audio.clear();platform.clear_audio();music.stop();
                    if(options.time_trial(*course,options.game->car(options.game->current_car())))return SimulationScreenAction::Closed;
                    // open_menu_entry_page return mode 12: one day per visit,
                    // including a cancelled start, not per retry within GTMAIN.
                    options.game->advance_day();music.page("gtf-tt.htm",true);open("gtf-tt.htm");
                    previous=buttons_now();repeat.fill(0);deadline=SDL_GetTicksNS();audio.play(5);
                }else audio.play(6);
            }
            else if(auto exam=simulation_license_command(target);exam && options.game){
                auto notice=simulation_license_notice(options.game->license_records(),*exam);
                if(!notice.empty()){event_notice_origin=name;open(notice);purchase_dialog=true;audio.play(6);}
                else if(options.license){audio.clear();platform.clear_audio();music.stop();
                    if(options.license(*exam))return SimulationScreenAction::Closed;
                    music.page(exam->return_page,true);open(exam->return_page);previous=buttons_now();repeat.fill(0);deadline=SDL_GetTicksNS();audio.play(5);
                }else audio.play(6);
            }
            else if(auto event=simulation_event_command(target);event && options.game){
                std::optional<CarSettings> car;if(options.game->current_car()>=0)car=options.game->car(options.game->current_car());
                auto notice=simulation_entry_notice(database,car?&*car:nullptr,event->group,event->event,options.game->entry_progress());
                if(notice){event_notice_origin=name;open(simulation_entry_notice_page(notice));purchase_dialog=true;audio.play(6);}
                else if(options.event){audio.clear();platform.clear_audio();music.stop();
                    if(options.event(*event,*car))return SimulationScreenAction::Closed;
                    if(options.event_returns_to_title && options.event_returns_to_title())return SimulationScreenAction::Title;
                    music.page(event->return_page,true);open(event->return_page);previous=buttons_now();repeat.fill(0);deadline=SDL_GetTicksNS();audio.play(5);
                }else audio.play(6);
            }
            else if((target=="SAVE" || target=="LOAD") && save_load){save_load->enter(target=="SAVE");audio.play(5);}
            else if(lower(target)=="trade.htm" && options.game){
                auto trade=options.trade;trade.fast=options.fast;if(!trade.memory_cards)trade.memory_cards=options.memory_cards;trade.music=&music.player();trade.audio=&audio;
                if(!trade.max_frames)trade.max_frames=options.max_frames;
                auto result=run_simulation_trade_screen(platform,data,*options.game,trade);
                if(result==TradeScreenAction::Closed)return SimulationScreenAction::Closed;
                if(result==TradeScreenAction::FrameLimit)return SimulationScreenAction::FrameLimit;
                previous=buttons_now();repeat.fill(0);deadline=SDL_GetTicksNS();audio.play(5);
            }
            else if(options.command && options.command(target))audio.play(5);
            else if(lower(target)=="title.htm")return SimulationScreenAction::Title;
            else if(std::find(resources.names().begin(),resources.names().end(),lower(target))!=resources.names().end()){
                auto next=resources.page(target);
                if(resources.has_image(next.background)){if(on_detail()){inspected_offer.reset();inspected_car.reset();}open(target);audio.play(5);}else audio.play(6);
            }
            else if(!target.empty())audio.play(6); // Special commands require their native handlers.
        }else if(!card_pages && !list_input && ((trigger&(Cross|Circle)) || (!purchase_dialog && name!="change.htm" && (trigger&(Triangle|Square)))))audio.play(6);
        renderer.upload(0,0,640,480,background);
        if(name=="wash.htm" && options.game){
            auto frame_spin=wash_spin;
            if(wash_frames){if(wash_frames%22==0)audio.play(7);wash_dirt-=wash_dirt_step;--wash_frames;}else wash_spin=5;
            if(options.game->current_car()>=0){if(!preview)preview.emplace(data,system,database);auto car=options.game->car(options.game->current_car());car[90]=std::uint8_t(wash_dirt);car[91]=std::uint8_t(wash_dirt>>8);preview->load(car);preview->draw(renderer,false,false,false,true,frame_spin);}
            auto car=options.game->current_car()>=0?options.game->car(options.game->current_car()):CarSettings{};
            if(!(car[90]|car[91])){const unsigned mode=0xe1000040u,box[]={0x62606060u,486u|(226u<<16),130u|(130u<<16)};renderer.submit({&mode,1});renderer.submit(box);}
        }
        if(auto maker=sale_dealer(name);maker && options.game){
            auto digits=std::to_string(options.game->sale_price_cents(database,maker)/100);for(int i=int(digits.size())-3;i>0;i-=3)digits.insert(i,",");font.draw(1,420,346,digits);
            if(options.game->current_car()>=0){auto car=options.game->car(options.game->current_car());if(!preview)preview.emplace(data,system,database);preview->load(car);preview->draw(renderer,false,false,true);
                auto base=database.row(13,(car[0]|(unsigned(car[1])<<8))&4095);logo.load({reinterpret_cast<const char*>(base.data()),5});logo.draw(192,64);}
        }
        if(!sale_origin.empty() && sale_car){auto base=database.row(13,((*sale_car)[0]|(unsigned((*sale_car)[1])<<8))&4095);logo.load({reinterpret_cast<const char*>(base.data()),5});logo.draw(192,160);}
        if(racing_preview){if(!preview)preview.emplace(data,system,database);preview->load(*racing_preview);preview->draw(renderer,false,true);}
        if(part_dialog){font.draw(0,(640-font.width(0,part_subject))/2,180,part_subject);
            if(part_power_diff){if(part_power.first==part_power.second){const unsigned mode=0xe1000040u,box[]={0x62ffffffu,274u<<16,640u|(49u<<16)};renderer.submit({&mode,1});renderer.submit(box);}
                else {font.draw(1,229,288,std::to_string(part_power.first)+"HP",0x347500);font.draw(1,352,288,std::to_string(part_power.second)+"HP",0x8080);}}
        }
        if(shop_page){
            unsigned kind=shop_page->kind;int y=kind>=42?332:kind<=21?354:kind<=25?365:304;
            std::string price="- - - -";
            if(shop_owned)price=notice_text(g_gtmenu_loc_already_owned_label);
            else if(shop_page->offer){price=std::to_string(shop_page->offer->price_cents/100);for(int i=int(price.size())-3;i>0;i-=3)price.insert(i,",");}
            bool available=shop_page->offer && !shop_owned;
            font.draw(0,510-font.width(0,price),y,price,available?0x808080:0x807040);
            if(available && shop_power){int line=y+30;for(auto value:{shop_power->first,shop_power->second}){auto text=std::to_string(value)+"HP";font.draw(0,510-font.width(0,text),line,text);line+=30;}}
            else if(kind>=26 && kind<=41)for(int line:{y+30,y+60})font.draw(0,510-font.width(0,"- - - -"),line,"- - - -");
            if(!shop_page->offer || shop_owned){const unsigned mode=0xe1000040u,box[]={0x62606060u,521u|(299u<<16),92u|(92u<<16)};renderer.submit({&mode,1});renderer.submit(box);}
        }
        if(name=="car-spec.htm" && specification_page)specification_page->draw(renderer,font);
        if(name=="car-spec2.htm" && fitted_parts)fitted_parts->draw(font);
        if((on_detail() || info_active) && has_car()){
            if(!preview)preview.emplace(data,system,database);
            preview->load(viewed_car());preview->draw(renderer,info_active);
        }
        if(has_car() && (on_detail() || name=="change.htm" || info_active || purchase_dialog)){
            auto car=viewed_car();auto base=database.row(13,(car[0]|(unsigned(car[1])<<8))&4095);
            logo.load({reinterpret_cast<const char*>(base.data()),5});logo.draw(info_active?80:(name=="change.htm" || purchase_dialog)?192:352,info_active?48:(name=="change.htm" || purchase_dialog)?160:240);
            if(on_detail() && (base[4]=='r' || base[1]=='-')){
                const unsigned subtract=0xe1000040u,disabled[]={0x62606060u,448u|(322u<<16),70u|(70u<<16)};
                renderer.submit({&subtract,1});renderer.submit(disabled);
            }
            if(on_detail()){
                if(!stats_settings || *stats_settings!=car){stats=simulation_car_stats(database,car);stats_settings=car;}
                auto label=[&](unsigned offset){if(offset>=notices.size())throw std::invalid_argument("Missing car information label");auto end=std::find(notices.begin()+offset,notices.end(),0);if(end==notices.end())throw std::invalid_argument("Unterminated car information label");return std::string(reinterpret_cast<const char*>(notices.data()+offset),std::size_t(end-(notices.begin()+offset)));};
                constexpr const char* drives[]={"FR","FF","4WD","MR","RR"};
                if(stats.drivetrain>=std::size(drives))throw std::invalid_argument("Invalid car information drivetrain");
                font.draw(1,108,306,label(703)+" "+drives[stats.drivetrain]);
                // carinfo_draw_overlay applies this conversion after the US dyno calculation too.
                auto power=inspected_offer?(base[408]|(unsigned(base[409])<<8)):unsigned(stats.peak_power);
                auto mass=inspected_offer?(base[90]|(unsigned(base[91])<<8)):stats.mass_kg;
                font.draw(1,108,336,std::to_string(power*1000/1014)+label(2390));
                font.draw(1,108,366,std::to_string(mass*22046/10000)+"lb");
                if(inspected_offer){auto price=inspected_offer->price_cents/100;auto digits=std::to_string(price).size();int width=int(digits)*14+int((digits-1)/3)*4;
                    font.draw(0,108,276,label(695),0x80);font.amount(0,124+font.width(0,label(695))+width,276,price,0x80);
                    if(!showroom_offer){const unsigned subtract=0xe1000040u,disabled[]={0x62ffffffu,480u|(60u<<16),134u|(32u<<16)};
                    renderer.submit({&subtract,1});renderer.submit(disabled);}}
            }
            if(on_detail() && !(car[34]|car[35])){
                auto model=system.car_index(std::string(reinterpret_cast<const char*>(base.data()),5));
                const auto& colors=system.car_colors.at(model);char color_code=0;
                for(unsigned i=0;i<colors[0];++i)if(colors[1+i*2]==(car[1]>>4)){color_code=char(colors[2+i*2]);break;}
                auto color=database.color_name((car[0]|(unsigned(car[1])<<8))&4095,color_code);
                font.draw(0,128,98,color.empty()?"Unknown":color);
            }
        }
        if(garage){
            auto box=garage->box();auto xy=[](int x,int y){return unsigned(std::uint16_t(x))|(unsigned(std::uint16_t(y))<<16);};
            auto fill=[&](int x,int y,int w,int h,unsigned rgb){const unsigned packet[]={0x60000000u|rgb,xy(x,y),unsigned(w)|(unsigned(h)<<16)};renderer.submit(packet);};
            unsigned top=0xe3000000u|box.x|(unsigned(box.y)<<10),bottom=0xe4000000u|(box.x+box.w-1)|(unsigned(box.y+box.h-1)<<10);
            renderer.submit({&top,1});renderer.submit({&bottom,1});
            if(garage->active())fill(box.x+2,garage->row_y(garage->selected())+1,box.w,30,unsigned(bar_shade));
            auto count=dealer_list?unsigned(offers.size()):options.game->car_count();
            for(unsigned i=0;i<count;++i){int y=garage->row_y(i);if(y+30<int(box.y) || y>=int(box.y+box.h))continue;
                CarSettings car{};if(dealer_list){car[0]=offers[i].base_id&255;car[1]=offers[i].base_id>>8;}else car=options.game->car(i);
                font.draw(0,box.x+8,y+6,database.full_name(car));
                if(dealer_list)font.amount(0,box.x+box.w-8,y+6,offers[i].price_cents/100,0x808080);
                const unsigned line[]={0x40606060,xy(box.x,y+30),xy(box.x+box.w,y+30)};renderer.submit(line);
            }
            if(!count){
                if(notices.size()<1282 || std::string_view(reinterpret_cast<const char*>(notices.data()+1277),5)!=std::string_view("None\0",5))throw std::invalid_argument("Unexpected US empty list label");
                // scroll_list_draw: g_gtmenu_us_loc_nothing_label, measured and drawn with face 1.
                auto nothing=notice_text(1277);font.draw(1,box.x+(box.w-font.width(1,nothing))/2,box.y+box.h/2-20,nothing);
            }
            top=0xe3000000;renderer.submit({&top,1});renderer.submit({&clip,1});
            fill(box.x,box.y,box.w,2,0x8080);fill(box.x,box.y,2,box.h,0x8080);
            fill(box.x+box.w,box.y,2,box.h+2,0x8080);fill(box.x,box.y+box.h,box.w,2,0x8080);
            if(garage->active()){bar_shade+=bar_step*5;if(bar_shade>=129){bar_step=-1;bar_shade=128;}if(bar_shade<0){bar_step=1;bar_shade=0;}}
        }
        if(options.game && !purchase_dialog && !part_dialog && sale_origin.empty() && event_notice_origin.empty() && !info_active && !simulation_page_hides_status(name)){
            font.amount(0,310,416,options.game->credits());
            // draw_game_day_us: g_gtmenu_us_loc_day_fmt ("Day %4d", validated above).
            char day[48];std::snprintf(day,sizeof(day),notice_text(144).c_str(),int(options.game->day()));
            font.draw(0,24,416,day);
            if(options.game->current_car()>=0)font.draw(0,400,416,database.model_name(options.game->car(options.game->current_car())));
        }
        // page_widgets_draw tail: page pulse/HiFi boxes, license results, class
        // icons and event trophies (US GTMENU draw order and coordinates).
        {
            auto darken=[&](int x0,int y0,int x1,int y1,unsigned level){level&=255;
                const unsigned mode=0xe1000040u,box[]={0x62000000u|level|(level<<8)|(level<<16),unsigned(std::uint16_t(x0))|(unsigned(std::uint16_t(y0))<<16),unsigned(x1-x0+1)|(unsigned(y1-y0+1)<<16)};
                renderer.submit({&mode,1});renderer.submit(box);};
            auto pulse_box=[&](int x0,int y0,int x1,int y1){
                darken(x0,y0,x1,y1,pulse_level);pulse_level+=pulse_direction*3;
                if(pulse_level>100){pulse_direction=-1;pulse_level=100;}if(pulse_level<3){pulse_direction=1;pulse_level=0;}};
            auto kind=simulation_page_kind(name);
            if(kind.sub==50 || kind.sub==51 || kind.id==18)pulse_box(546,58,615,93);
            if(kind.id==19)pulse_box(546,58,615,129);
            if(kind.id==19 && options.layout.hifi_locked)darken(546,90,611,122,255);
            if(kind.id==39)pulse_box(549,60,610,90);
            if(options.game){
                auto save=options.game->save_data();
                auto award=[&](unsigned tier){return save[license_ranks_offset+8*(tier-1)+7]!=0;};
                auto trophy=[&](unsigned race){return int(save[16556+race]);};
                if(kind.id>=9 && kind.id<=11){
                    unsigned group=kind.id-9;int y=58;std::uint32_t total=0;
                    for(unsigned i=0;i<8;++i,y+=38){
                        unsigned grade=save[license_ranks_offset+group*8+i];std::uint32_t time=0;
                        if(grade>3)grade=0; // Corrupt saves draw as untested instead of closing the menu.
                        if(grade){unsigned at=license_records_offset+(group*8+i)*224+(3-grade)*28+12;
                            time=save[at]|(unsigned(save[at+1])<<8)|(unsigned(save[at+2])<<16)|(unsigned(save[at+3])<<24);
                            logo.icon(138,y,3-grade+19);total+=time;}
                        font.draw(0,500,y+6,simulation_lap_time(time));
                    }
                    font.draw(0,500,y+6,simulation_lap_time(award(group+1)?total:0));
                }
                if(kind.sub>=54 && kind.sub<=56)logo.icon(110,412,kind.sub-54);
                if(++badge_blink>60)badge_blink=1;
                auto rank=[&](int x,int y,int value){
                    if(value<=0)return;if(value<=3){logo.icon(x,y,18+value);return;}
                    font.draw(1,x+6,y+5,std::to_string(value),0x185880);};
                bool blink=badge_blink<30;
                if(kind.id==18){
                    if(blink){if(award(1))for(int x:{0xb7,0x13d,0x1c4,0x24b})logo.icon(x,142,23);
                        if(award(2))for(int x:{0xf0,0x172,0x1f9})logo.icon(x,300,23);}
                    rank(0x7f,0x68,trophy(7));rank(0x104,0x68,trophy(8));rank(0x18b,0x68,trophy(9));rank(0x211,0x68,trophy(6));
                    rank(0xc1,0x106,trophy(16));rank(0x148,0x106,trophy(17));rank(0x1cd,0x106,trophy(18));
                }else if(kind.id==19){
                    if(blink){if(award(2)){logo.icon(0xda,138,23);logo.icon(0xdc,293,23);}
                        if(award(3)){logo.icon(0x176,138,23);logo.icon(0x212,138,23);logo.icon(0x178,293,23);logo.icon(0x214,293,23);}}
                    rank(0xa2,0x60,trophy(15));rank(0x13f,0x60,trophy(19));rank(0x1d9,0x60,trophy(20));
                    rank(0xa2,0xfc,trophy(4));rank(0x13e,0xfc,trophy(5));rank(0x1da,0xfc,trophy(21));
                }else if(kind.id==13){
                    if(blink){if(award(1))logo.icon(0x192,111,23);if(award(2)){logo.icon(0x233,111,23);logo.icon(0x192,281,23);}
                        if(award(3))logo.icon(0x233,281,23);}
                    rank(0x15e,0x3f,trophy(0));rank(0x1fc,0x3f,trophy(1));rank(0x15d,0xed,trophy(2));rank(0x1fc,0xed,trophy(3));
                }
            }
        }
        // Original pulse_sprite: additive semitransparent, modulated sprite.
        const std::uint32_t cursor[]={0xe100025f,0x66000080u|(unsigned(shade)<<8),
            std::uint32_t(std::uint16_t(nav.x()))|(std::uint32_t(std::uint16_t(nav.y()))<<16),
            96u|(128u<<8)|((40u|(480u<<6))<<16),32u|(32u<<16)};
        if(save_load)save_load->draw();
        if((!garage || !garage->active()) && !(save_load && save_load->active())){renderer.submit(std::span(cursor).first(1));renderer.submit(std::span(cursor).subspan(1));shade+=pulse*40;if(shade>=256){shade=255;pulse=-1;}if(shade<0){shade=0;pulse=1;}}
        platform.present_display(renderer,0,0,640,480);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,640,480);return image;};
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        auto song=music.player().render(unsigned(pcm.size()/2));
        if(options.observe_music)options.observe_music(frame,music.current(),song);
        if(platform.queued_music_frames()>4410)platform.clear_music();platform.queue_music(song);
        if(options.observe)options.observe(frame,name,nav,shown());
        if(garage && options.observe_garage)options.observe_garage(frame,*garage);
        if(options.max_frames && frame>=options.max_frames)return SimulationScreenAction::FrameLimit;
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}

