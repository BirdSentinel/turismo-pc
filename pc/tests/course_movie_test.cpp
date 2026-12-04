#include "course.hpp"
#include "menu.hpp"
#include "platform.hpp"
#include <iostream>
#include <stdexcept>
extern "C" {
int course_select_enter(),course_select_draw(int,int,int,int,int);
void movie_tick_us(),course_movie_pause(),course_movie_stop();
extern signed char g_gtos_menu_cmd_mode;
}
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and output path");
    PrimitiveRenderer renderer;CourseMovie movie(renderer,argv[1]);
    constexpr unsigned counts[]={1166,1117,935,738,1120,694,807,1124,843};unsigned decoded=0;
    for(unsigned clip=0;clip<9;++clip){
        movie.select(clip);check(movie.shown_buffer()==-1,"Stale course movie after selection");
        for(unsigned tick=1;tick<=15;++tick){movie.tick();check(movie.frame_number()==0 && movie.shown_buffer()==-1,"Course movie startup delay");}
        unsigned previous=0,frames=0,first_ready=0;bool restarted=false;
        auto before=renderer.read_display(0,0,1024,512);
        for(unsigned tick=16;tick<3000;++tick){
            movie.tick();auto frame=movie.frame_number();int shown=movie.shown_buffer();
            if(previous && frame==0){check(previous==counts[clip],"Movie restarted before source end");restarted=true;break;}
            if(frame!=previous){check(frame==previous+1,"Preview skipped/reordered frames");++frames;++decoded;previous=frame;}
            if(frame && !first_ready)first_ready=tick;
            if(first_ready && tick<first_ready+2)check(shown==-1,"Preview ignored two-draw visibility delay");
            if(first_ready && tick>=first_ready+2)check(shown==int(frame&1),"Wrong preview display buffer");
            if(frame==1){
                auto after=renderer.read_display(0,0,1024,512);
                for(int y=0;y<512;++y)for(int x=0;x<1024;++x)
                    if(x<448 || x>=608 || y<128 || y>=208)check(after.pixels[y*1024+x]==before.pixels[y*1024+x],"Preview overwrote unrelated texture/framebuffer");
            }
        }
        check(restarted && frames==counts[clip],"Preview did not play its whole clip");
        for(unsigned tick=0;tick<8;++tick)movie.tick();check(movie.frame_number()>0,"Preview did not restart playback");
        auto frame=movie.frame_number();movie.pause();
        for(unsigned tick=0;tick<20;++tick){movie.tick();check(movie.shown_buffer()==-1 && movie.frame_number()==frame,"Paused preview kept playing");}
        movie.stop();check(movie.shown_buffer()==-1,"Stopped preview remains visible");
    }
    movie.select(0);for(unsigned n=0;n<40;++n){movie.tick();movie.shown_buffer();}
    movie.select(8);for(unsigned n=0;n<15;++n){movie.tick();check(movie.frame_number()==0 && movie.shown_buffer()==-1,"Rapid selection retained old stream");}
    bool rejected=false;try{movie.select(9);}catch(const std::out_of_range&){rejected=true;}check(rejected,"Ending accepted as course preview");
    movie.reset();check(movie.frame_number()==0 && movie.shown_buffer()==-1,"Preview reset");
    Platform platform;ArcadeMenuAssets assets(renderer,argv[1]);MenuRenderer painter(renderer);CourseRuntime runtime(renderer,assets,argv[1]);
    g_gtos_menu_cmd_mode=0;course_select_enter();
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    auto draw=[&]{const std::uint32_t clear[]={0x60000000,0,320u|(240u<<16)};renderer.submit(clear);painter.render([]{course_select_draw(32,0,0,0,255);});return renderer.read_display(0,0,320,240);};
    auto still=draw();
    for(unsigned n=0;n<180;++n){movie_tick_us();draw();}
    auto moving=draw();check(moving.pixels!=still.pixels && runtime.movie.frame_number()>60,"Original course draw did not show movie");
    std::filesystem::create_directories(argv[2]);platform.present(moving);platform.save_frame(std::filesystem::path(argv[2])/"course-movie.bmp");
    course_movie_pause();course_movie_stop();check(draw().pixels==still.pixels,"Preview did not restore original static fallback");
    std::cout<<"PASS: all nine course clips, "<<decoded<<" frames, looping, delay, double buffers, pause/reselection, texture preservation and original menu draw\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
