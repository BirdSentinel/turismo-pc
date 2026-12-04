#pragma once
#include "course_surface.hpp"
#include "wheel_contact.hpp"
namespace turismo {
class DrivingLines {
public:
    explicit DrivingLines(const RaceCourseAssets&);
    DrivingLines(const DrivingLines&)=delete;
    DrivingLines& operator=(const DrivingLines&)=delete;
    unsigned size(unsigned line) const;
    std::array<int,10> waypoint(unsigned line,unsigned index) const;
    int pick(unsigned preferred) const;
    int toward(unsigned line,bool toward_one) const;
    std::optional<std::array<int,2>> sample(unsigned line,int distance,unsigned hint=0) const;
    void set_car_line(CarPhys&,unsigned line) const;
    void check_braking(CarPhys&) const;
    void update_pit_state(CarPhys&,int previous_distance,unsigned lap_limit,int rate,bool practice=false) const;
    void initialize_pit_car(CarPhys&,unsigned index) const;
    std::vector<int> pit_headings() const;
    // Original C routines use these globals only while this scope is alive.
    class Scope {
    public:
        explicit Scope(const DrivingLines&);
        ~Scope();
        Scope(const Scope&)=delete;
    private:
        void* previous_table_;
        int* previous_length_;
        const RaceCourseAssets* previous_course_;
    };
private:
    const RaceCourseAssets& course_;
    int length_;
    struct Table {int flag=-1,pad=0;void* lines[8]{};} table_;
    std::array<std::vector<int>,7> storage_;
};
}
