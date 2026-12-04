#include "adpcm.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
AdpcmSample::AdpcmSample(std::span<const std::uint8_t> bank,std::size_t offset){
    auto stream=sound_sample_stream(bank,offset);blocks.assign(stream.begin(),stream.end());
    for(std::size_t at=0;at<blocks.size();at+=16){
        if((blocks[at]>>4)>4 || (blocks[at]&15)>12)throw std::runtime_error("Unsupported ADPCM filter/shift");
        if(blocks[at+1]&4)loop_block=at/16;
    }
    repeat=(blocks[blocks.size()-15]&2)!=0;
}
AdpcmDecoder::AdpcmDecoder(std::shared_ptr<const AdpcmSample> sample):sample_(std::move(sample)){
    if(!sample_ || sample_->blocks.empty())throw std::invalid_argument("Missing ADPCM sample");
}
void AdpcmDecoder::reset(){block_=0;position_=28;previous_=older_=0;ended_=false;}
std::int16_t AdpcmDecoder::next(){
    if(ended_)return 0;
    if(position_==28){
        if(block_==sample_->blocks.size()/16){
            if(!sample_->repeat){ended_=true;return 0;}
            block_=sample_->loop_block;
        }
        auto at=block_*16;unsigned shift=sample_->blocks[at]&15,filter=sample_->blocks[at]>>4;
        // Format predictor coefficients, Q6. Each feedback product floors
        // separately; clipped samples become the next prediction history.
        constexpr int coefficients[5][2]={{0,0},{60,0},{115,-52},{98,-55},{122,-60}};
        for(unsigned n=0;n<28;++n){
            int nibble=(sample_->blocks[at+2+n/2]>>((n%2)*4))&15;
            if(nibble>=8)nibble-=16;
            int residual=(nibble*4096)>>shift;
            int feedback=(previous_*coefficients[filter][0]>>6)+(older_*coefficients[filter][1]>>6);
            auto value=static_cast<std::int16_t>(std::clamp(residual+feedback,-32768,32767));
            decoded_[n]=value;older_=previous_;previous_=value;
        }
        ++block_;position_=0;
    }
    return decoded_[position_++];
}
}
