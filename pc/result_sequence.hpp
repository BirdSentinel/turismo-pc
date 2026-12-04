#pragma once
extern "C" {
#include "generated/native/result_menu_native.h"
}
#include <cstdint>
#include <vector>
namespace turismo {
enum class ResultDestination {None,NameEntry,Exit};
struct ResultStep {ResultDestination destination=ResultDestination::None;std::vector<unsigned> sounds;};
// Original result_update/animate/spin state. Rendering and name entry consume
// this same ResultMenu layout; no PS1 address or instruction execution.
class ResultSequence {
public:
    ResultSequence(unsigned mode,unsigned record_mask,int rank,unsigned lap_count);
    ResultSequence(const ResultSequence&)=delete;
    ResultSequence& operator=(const ResultSequence&)=delete;
    ResultStep update(std::uint16_t pressed=0,std::uint16_t repeated=0);
    const ResultMenu& state() const{return state_;}
    unsigned music_track()const{return music_;}
private:
    ResultMenu state_{};
    unsigned music_=0;
    ResultDestination destination_=ResultDestination::None;
};
}
