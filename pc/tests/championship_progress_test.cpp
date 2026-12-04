#include "championship_progress.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
template<class F> void rejects(ChampionshipProgress& progress,F operation){
    auto step=progress.step();auto round=progress.round();auto points=progress.points();auto entrants=progress.entrants();
    bool rejected=false;try{operation();}catch(const std::exception&){rejected=true;}
    check(rejected,"Invalid transition accepted");
    check(progress.step()==step && progress.round()==round && progress.points()==points && progress.entrants()==entrants,"Rejected transition mutated championship");
}
ChampionshipRaceResult result(unsigned series,unsigned round,std::array<unsigned,6> order,bool qualifying){
    ChampionshipRaceResult r{};r.series=series;r.round=round;r.total_ms=60000;r.best_lap_ms=30000;r.lap_times={30000,30000};
    for(unsigned i=0;i<6;++i){r.finish_order[i]=static_cast<signed char>(order[i]);if(!order[i])r.rank=i;}
    if(qualifying){ChampionshipQualifying q{};q.order=order;q.player_rank=r.rank;
        for(unsigned i=0;i<6;++i)q.times[order[i]]=60000+100*i;
        r.total_ms=q.times[0];r.qualifying=q;}
    return r;
}
int main(int argc,char** argv){try{
    check(argc==2,"Need data");SystemData system(argv[1]);unsigned rounds=0;
    constexpr unsigned awards[]={9,6,4,3,2,1};
    for(unsigned series=0;series<22;++series)for(unsigned variant=0;variant<6;++variant){
        ChampionshipProgress p(system,series);std::array<unsigned,6> identity{0,1,2,3,4,5},previous_order=identity;
        std::array<unsigned,6> totals{};
        for(unsigned round=0;round<p.definition().rounds.size();++round){
            check(p.step()==ChampionshipStep::QualifyingPit && p.round()==round && p.race().phase==ChampionshipPhase::Pit,"Round entry incorrect");
            rejects(p,[&]{p.advance();});rejects(p,[&]{p.start_final();});
            std::array<unsigned,6> grid_order=previous_order;
            const bool skip=(round+variant)%3==0;
            unsigned rank=5;
            if(skip){if(variant%2)p.start_qualifying();p.skip_qualifying();}
            else{
                p.start_qualifying();check(p.race().phase==ChampionshipPhase::Qualifying,"Qualifying phase missing");
                grid_order={5,3,1,4,2,0};std::rotate(grid_order.begin(),grid_order.begin()+(round+variant)%6,grid_order.end());
                auto q=result(series,round,grid_order,true);rank=q.rank;
                auto bad=q;bad.round++;rejects(p,[&]{p.finish_qualifying(bad);});
                bad=q;bad.qualifying.reset();rejects(p,[&]{p.finish_qualifying(bad);});
                p.finish_qualifying(q);rejects(p,[&]{p.finish_qualifying(q);});
            }
            // Independent identity model: player remains slot 0, opponents follow
            // their classification order, carrying accumulated points with them.
            auto old_identity=identity;unsigned next=1;
            for(auto old_slot:grid_order)if(old_slot)identity[next++]=old_identity[old_slot];
            check(p.entrants()==identity && p.race().player_grid==rank,"Grid identity or player position lost");
            for(unsigned slot=0;slot<6;++slot)check(p.points()[slot]==totals[identity[slot]],"Points detached from entrant after qualifying");
            p.start_final();check(p.race().phase==ChampionshipPhase::Final && p.race().entrant_slots==identity,"Final race configuration incorrect");
            auto order=std::array<unsigned,6>{4,2,0,5,1,3};std::rotate(order.begin(),order.begin()+(round+variant)%6,order.end());
            auto final=result(series,round,order,false);
            auto bad=final;bad.finish_order[0]=bad.finish_order[1];rejects(p,[&]{p.finish_final(bad);});
            bad=final;bad.rank=(bad.rank+1)%6;rejects(p,[&]{p.finish_final(bad);});
            bad=final;bad.total_ms=0;rejects(p,[&]{p.finish_final(bad);});
            p.finish_final(final);rejects(p,[&]{p.finish_final(final);});
            for(unsigned place=0;place<6;++place)totals[identity[order[place]]]+=awards[place];
            for(unsigned slot=0;slot<6;++slot)check(p.points()[slot]==totals[identity[slot]],"Final points credited to wrong entrant");
            std::array<unsigned,6> sorted{0,1,2,3,4,5};
            std::sort(sorted.begin(),sorted.end(),[&](unsigned a,unsigned b){return p.points()[a]!=p.points()[b]?p.points()[a]>p.points()[b]:a>b;});
            check(p.standings().order==sorted && sorted[p.standings().player_rank]==0,"Overall standings incorrect");
            previous_order=order;p.advance();++rounds;
        }
        check(p.step()==ChampionshipStep::Complete,"Series did not terminate");rejects(p,[&]{p.advance();});rejects(p,[&]{p.race();});
    }
    for(unsigned stage=0;stage<5;++stage){ChampionshipProgress p(system,0);
        if(stage==1)p.start_qualifying();
        if(stage>=2)p.skip_qualifying();
        if(stage>=3)p.start_final();
        if(stage>=4)p.finish_final(result(0,0,{0,1,2,3,4,5},false));
        auto points=p.points();p.exit();check(p.step()==ChampionshipStep::Exited && p.points()==points,"Exit altered points");
        rejects(p,[&]{p.race();});rejects(p,[&]{p.start_qualifying();});rejects(p,[&]{p.exit();});}
    std::cout<<"PASS: "<<rounds<<" rounds across all 22 series, mixed qualifying/skips, entrant point continuity, duplicate results and exits\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
