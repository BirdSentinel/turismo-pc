#include "ending_credits.hpp"
#include <algorithm>
#include <iostream>
#include <set>
#include <stdexcept>
extern "C" {
#include "credits.h"
struct CreditSrc {int type;char* str;};
extern CreditSrc native_ending_k_gtend_credits_source_table[296];
extern CreditItem native_ending_credit_items[296];
extern int native_ending_g_gtend_credits_item_count,native_ending_g_gtend_credits_total_height;
}
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
int main(){try{
    PrimitiveRenderer renderer;BitmapFont font(renderer,15);reset_ending_credits(font);
    int total=0,index=0;std::set<std::string> expected,seen;
    constexpr int before[]={240,76,20,4,84,20,84,20};
    constexpr int after[]={100,26,26,12,26,12,26,12};
    for(auto src:native_ending_k_gtend_credits_source_table){
        if(src.type==9)break;
        if(src.type==8){total+=82;continue;}
        total+=before[src.type];auto& item=native_ending_credit_items[index++];
        int f=(src.type==3 || src.type==5 || src.type==7)?2:3;
        int width=font.width(f,src.str);
        check(item.type==src.type && item.str==src.str && item.y==total && item.font==f,"Original credits layout entry");
        check(item.w==width && item.h==(f==2?20:26) && item.x==(src.type>=6?320-width/2:608-width),"Original credits font metrics/alignment");
        expected.insert(src.str);total+=after[src.type];
    }
    check(index==native_ending_g_gtend_credits_item_count && total==native_ending_g_gtend_credits_total_height,"Credits layout totals");
    unsigned ticks=0,holds=0;int last_scroll=-2;EndingCreditsFrame frame;
    do {
        frame=advance_ending_credits();++ticks;
        check(frame.scroll==std::min(last_scroll+2,total+240),"Credits scroll cadence");last_scroll=frame.scroll;
        check(frame.remaining==std::max(total+240-frame.scroll,0),"Credits remaining scroll");
        if(frame.phase==1)++holds;
        for(auto& text:frame.text){
            if(text.y>=0 && text.y<480)seen.insert(text.text);
            check(text.y<481 && (text.color&0xff)<=80,"Credits visibility/color");
        }
        check(ticks<20000,"Credits never terminate");
    }while(!frame.done);
    check(seen==expected,"Some original credits never appear");
    check(holds==90 && frame.fade==297 && frame.remaining==0,"Credits hold/fade endpoint");
    reset_ending_credits(font);
    for(int tick=0;tick<100;++tick){frame=advance_ending_credits(tick==0);check(frame.done==(tick==99) && frame.fade==tick*3,"Start skip must fade for 100 updates");}
    reset_ending_credits(font);frame=advance_ending_credits();
    check(frame.scroll==0 && frame.fade==0 && frame.phase==0 && !frame.done,"Credits session reset");
    std::cout<<"PASS: authenticated 296-entry credits table; "<<index<<" lines, height "<<total<<", full "<<ticks<<"-update roll, 90-update hold, skip fade and restart\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
