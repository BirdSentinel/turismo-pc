#include "simulation_state.hpp"
#include "save_game.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
void write(Bytes& bytes,unsigned at,unsigned value){for(unsigned i=0;i<4;++i)bytes[at+i]=std::uint8_t(value>>(i*8));}
unsigned read(std::span<const std::uint8_t> bytes,unsigned at){unsigned value=0;for(unsigned i=0;i<4;++i)value|=unsigned(bytes[at+i])<<(i*8);return value;}
void defaults(Bytes& state,const LicenseDefinition& exam){auto at=license_records_offset+exam.index*224;write(state,at+12,exam.default_targets.gold_ms);write(state,at+40,exam.default_targets.silver_ms);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/output");SystemData system(argv[1]);CarDatabase db{std::filesystem::path(argv[1])};unsigned cases=0;
    for(unsigned group=0;group<3;++group)for(unsigned test=0;test<8;++test){auto exam=license_definition(system,db,group,test);Bytes state(46048);defaults(state,exam);LicenseRecords records(state);
        auto at=license_records_offset+exam.index*224;
        for(unsigned row=0;row<8;++row){state[at+row*28]='A'+row;for(unsigned i=16;i<28;++i)state[at+row*28+i]=std::uint8_t(row*16+i);}
        auto before=state;auto stored=records.store(exam,1,exam.default_targets.gold_ms-1);
        check(stored.medal==3 && stored.slot==0 && !stored.completed && !stored.all_gold && records.ranks(group)[test]==3,"New gold result");
        for(unsigned row=1;row<8;++row)check(std::equal(before.begin()+at+(row-1)*28,before.begin()+at+row*28,state.begin()+at+row*28),"Record shift lost names/reserved data");
        for(unsigned i=0;i<state.size();++i)if(i!=license_ranks_offset+exam.index && (i<at || i>=at+224))check(state[i]==before[i],"License store changed unrelated save data");
        records.name(group,test,0,"SDLDRIVER");check(std::string(reinterpret_cast<const char*>(state.data()+at))=="SDLDRIVER" && std::string(reinterpret_cast<const char*>(state.data()+free_run_name_offset))=="SDLDRIVER","License record name");
        auto tied=records.store(exam,1,exam.default_targets.gold_ms-1);check(tied.slot==1 && tied.medal==3,"Equal license time inserted before existing record");
        auto preserved=state;for(int failure:{-1,3,4,5}){auto failed=records.store(exam,failure,100);check(!failed.medal && failed.slot==-1 && !failed.completed && !failed.all_gold && state==preserved,"Failed license changed save");}
        for(unsigned i=0;i<8;++i)records.store(exam,1,exam.default_targets.gold_ms-1);
        auto full=records.store(exam,1,exam.default_targets.gold_ms-1);check(full.slot==-1 && full.medal==3,"Full equal leaderboard accepted ninth time");
        auto invalid_before=state;bool rejected=false;try{records.store(exam,0,100);}catch(const std::invalid_argument&){rejected=true;}check(rejected && state==invalid_before,"Invalid result mutated save");
        ++cases;
    }
    for(unsigned group=0;group<3;++group){Bytes state(46048);SimulationState game(state);game.enter();
        for(unsigned test=0;test<8;++test)defaults(state,license_definition(system,db,group,test));
        auto money=game.credits(),day=game.day();LicensePrizeAward award{};
        for(unsigned test=0;test<8;++test){auto exam=license_definition(system,db,group,test);award=game.award_license_result(system,db,group,test,1,exam.default_targets.pass_ms,7);
            check(award.result.medal==1 && award.result.completed==(test==7) && !award.result.all_gold && !award.car_added,"Bronze license completion flags");}
        check(game.entry_progress().license_awards[group]==1,"License completion did not unlock event admission");
        for(unsigned test=0;test<8;++test){auto exam=license_definition(system,db,group,test);award=game.award_license_result(system,db,group,test,1,exam.default_targets.gold_ms-1,7);
            check(!award.result.completed && award.result.all_gold==(test==7) && award.car_added==(test==7),"Gold completion prize flags");}
        constexpr const char* prizes[]={"dcphn","t-rdn","n-00n"};
        auto expected=db.settings(prizes[group],0);auto granted=game.car(0);
        // model_name is a localized display name; compare the actual base-car ID.
        check(award.car==prizes[group] && game.car_count()==1 && granted[0]==expected[0] && (granted[1]&15)==(expected[1]&15),"Original all-gold prize car identity");
        auto exam=license_definition(system,db,group,7);auto repeat=game.award_license_result(system,db,group,7,1,exam.default_targets.gold_ms-2,7);
        check(!repeat.car_added && !repeat.result.all_gold && game.car_count()==1 && game.credits()==money && game.day()==day,"Repeated gold duplicated award or changed money/day");
        std::filesystem::create_directories(argv[2]);auto path=std::filesystem::path(argv[2])/("license-"+std::to_string(group)+".sav");write_game_save(path,state);Bytes loaded(46048);check(load_game_save(path,loaded),"Load license save");
        SimulationState restored(loaded);check(restored.car_count()==1 && restored.car(0)==game.car(0) && std::equal(state.begin()+license_ranks_offset,state.begin()+license_records_offset+license_records_size,loaded.begin()+license_ranks_offset),"License/prize progress not persisted");
        ++cases;
    }
    for(unsigned group=0;group<3;++group){Bytes state(46048);SimulationState game(state);game.enter();
        for(unsigned i=0;i<100;++i)check(game.grant_prize_car(system,db,"dcphn",i),"Fill garage");
        for(unsigned test=0;test<8;++test)defaults(state,license_definition(system,db,group,test));
        std::fill_n(state.begin()+license_ranks_offset+group*8,7,3);
        auto before=state;auto exam=license_definition(system,db,group,7);
        auto award=game.award_license_result(system,db,group,7,1,exam.default_targets.gold_ms-1,7);
        check(award.result.completed && award.result.all_gold && !award.car_added && game.car_count()==100,"Full garage lost license completion or overflowed");
        check(std::equal(before.begin()+68,before.begin()+11156,state.begin()+68),"Full garage award changed garage/money/day");
        auto repeat=game.award_license_result(system,db,group,7,1,exam.default_targets.gold_ms-2,7);
        check(!repeat.result.all_gold && !repeat.car_added,"Full garage completion retried prize");
        auto preserved=state;bool rejected=false;try{game.award_license_result(system,db,group,7,0,100,7);}catch(const std::invalid_argument&){rejected=true;}
        check(rejected && preserved==state,"Invalid award partially mutated save");++cases;
    }
    std::cout<<"PASS: "<<cases<<" license leaderboard/class award workflows, ties, failure isolation, names, original gold prize cars and save/reload\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
