#pragma once
#include "wheel_contact.hpp"
namespace turismo {
class RaceStandings {
public:
    explicit RaceStandings(std::span<CarSlot>);
    void update(std::span<CarSlot>);
    std::span<const signed char> order() const{return std::span(order_).first(count_);}
private:
    std::array<signed char,6> order_{};
    unsigned count_;
};
}
