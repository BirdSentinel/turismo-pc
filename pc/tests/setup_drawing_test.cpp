#include "setup_drawing.hpp"
#include "car_setup_values.hpp"
#include "simulation_shop.hpp"
#include "platform.hpp"
#include <iostream>
#include <stdexcept>
#include <set>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");Platform platform;PrimitiveRenderer renderer;SetupDrawing drawing(renderer,argv[1]);
    CarDatabase database{std::filesystem::path(argv[1])};auto stock=database.settings("tspnn",0);std::filesystem::create_directories(argv[2]);
    const unsigned tables[]={33,33,33,33,31,17,35,23,30};
    const char* titles[]={"Spring Rate","Ride Height","Damper","Camber","Stabilizer","Brake Balance","Turbo Boost","Gear Ratio","Downforce"};
    auto fitting=[&](const CarSettings& car,unsigned table){auto result=simulation_shop_parts(database,car,table);
        // Brake controllers are selected by their shop page, not the generic part list.
        if(table==17){unsigned base=car[0]|(unsigned(car[1]&15)<<8);for(unsigned id=1;id<=database.row_count(17);++id){auto row=database.row(17,id);
            if((row[10]|(unsigned(row[11])<<8))==base)result.push_back({17,id,simulation_part_price(database,17,id)});}}return result;};
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});unsigned frames=0;
    for(unsigned kind=0;kind<9;++kind){auto base=stock;auto offers=fitting(base,tables[kind]);
        for(unsigned id=1;offers.empty() && id<=database.row_count(0);++id){auto row=database.row(0,id);std::copy_n(row.begin(),96,base.begin());
            if(base[0] || (base[1]&15))offers=fitting(base,tables[kind]);}
        check(!offers.empty(),"Missing adjustable car fixture");
        auto car=simulation_part_preview(database,base,offers.back());CarSetupEditor editor(database,car,static_cast<CarSetupKind>(kind));auto original=car;
        for(unsigned frame=1;frame<=70;++frame){editor.update(frame%10==0?0x40:0);auto selected=editor.sliders().selected();std::vector<short> values;
            for(const auto& item:editor.sliders().values())values.push_back(item.value);
            const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);drawing.draw(editor.sliders(),titles[kind],frame);
            check(editor.sliders().selected()==selected && car==original,"Drawing changed selection or committed settings");
            for(unsigned i=0;i<values.size();++i)check(editor.sliders().values()[i].value==values[i],"Drawing changed slider values");
            platform.present(renderer.read_display(0,0,320,240));++frames;
            if(frame==69)platform.save_frame(std::filesystem::path(argv[2])/("setup-"+std::to_string(kind)+".bmp"));
        }
    }
    unsigned page_frames=0;std::set<std::string> help_lines;
    for(unsigned variant=0;variant<2;++variant){auto car=stock;
        if(variant)for(unsigned table:{33u,31u,32u,17u,35u,23u,30u}){auto offers=fitting(car,table);if(!offers.empty())car=simulation_part_preview(database,car,offers.back());}
        auto original=car;auto values=setup_page_values(database,car);SetupNavigation navigation(car_setup_enabled(database,car));
        constexpr unsigned counts[]={6,2,1};
        for(unsigned category=0;category<3;++category){if(category)navigation.update(0x40);
            auto generic=drawing.page_help(navigation);check(!generic.empty(),"Missing category selection help");help_lines.emplace(generic);
            for(unsigned frame=0;frame<17;++frame){const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);drawing.draw_page(navigation,values,frame);
                check(!navigation.in_page() && navigation.category()==category,"Icon drawing changed focus");platform.present(renderer.read_display(0,0,320,240));++page_frames;
                if(frame==8)platform.save_frame(std::filesystem::path(argv[2])/("icons-"+std::to_string(variant)+"-"+std::to_string(category)+".bmp"));}
            navigation.update(0x4000);
            for(unsigned row=0;row<counts[category];++row){auto help=drawing.page_help(navigation);
                check(!help.empty() && help!=generic && drawing.drawing.font.width(2,help)<=320,"Missing or overflowing row help");help_lines.emplace(help);
                if(category==0 && row==3)check(help.find("Camber")!=std::string_view::npos,"Camber help mapped to another row");
                if(category==0 && row==4)check(help.find("Stabilizer")!=std::string_view::npos,"Stabilizer help mapped to another row");
                for(unsigned frame=0;frame<17;++frame){
                const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);drawing.draw_page(navigation,values,frame);
                check(car==original && navigation.category()==category && navigation.selected()==row && navigation.in_page(),"Category drawing changed navigation/car");
                platform.present(renderer.read_display(0,0,320,240));++page_frames;
                if(frame==8 && row==0)platform.save_frame(std::filesystem::path(argv[2])/("page-"+std::to_string(variant)+"-"+std::to_string(category)+".bmp"));
            }navigation.update(0,0x40);}navigation.update(0x1000);
        }
    }
    check(help_lines.size()==10,"Expected nine distinct setting help lines and category prompt");
    std::cout<<"PASS: "<<frames<<" original setup slider frames and "<<page_frames<<" category page frames, stock/fitted values, all rows/pulse phases and state isolation\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
