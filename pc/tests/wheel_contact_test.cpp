#include "wheel_contact.hpp"
#include "fixed_math.hpp"
#include "suspension.hpp"
#include "body_pose.hpp"
#include "race_car_pose.hpp"
#include "drivetrain.hpp"
#include <cstring>
#include <cmath>
#include <iostream>
#include <stdexcept>
using namespace turismo;
extern "C" {
alignas(4) unsigned char reference_wheel_query_storage[4+24*24]{};
void reference_build_wheel_surface_queries(CarSlot*,int);
}
void check(bool v,const char* s){if(!v)throw std::runtime_error(s);}
void put(Bytes& b,unsigned p,std::uint32_t v,unsigned n=4){for(unsigned j=0;j<n;++j)b.at(p+j)=static_cast<unsigned char>(v>>(8*j));}
int main(int argc,char** argv){try{
    if(argc<2)throw std::runtime_error("Expected data path");
    RaceCourseAssets course(argv[1],0);course.geometry.assign(512,0);course.blocks.resize(1);auto& b=course.blocks[0];b={};
    b.previous=b.next=65535;b.surface_grid=164;b.meshes[0].vertices=280;b.meshes[0].vertex_count=4;
    put(course.geometry,168,10,2);put(course.geometry,170,10,2);
    for(auto& c:b.surfaces)c={320};
    const int xyz[4][3]={{0,0,100},{1000,0,100},{1000,1000,100},{0,1000,100}};
    for(unsigned j=0;j<4;++j)for(unsigned k=0;k<3;++k)put(course.geometry,280+j*8+k*2,xyz[j][k],2);
    put(course.geometry,320,0x40000000u|(1<<9)|(2<<18));put(course.geometry,324,3|(4u<<28)|(1u<<23)|(2u<<25));
    std::array<CarSlot,2> cars{};std::array<WheelContactSample,8> samples{};
    for(auto& slot:cars){auto& car=slot.phys;car.pos[0]=8000;car.pos[1]=8000;car.pos[2]=2000;
        car.axis_x[0]=4096;car.axis_y[1]=4096;car.axis_z[2]=4096;
        car.cfg.c0c=300;car.cfg.c0e=200;car.cfg.c18=100;car.cfg.c1a=80;car.fwd_speed=300000;
        car.flags_3a=1;for(auto& w:car.w)w.ground_height=800;
    }
    // Independent second car remains outside the grid.
    cars[1].phys.pos[0]=-10000;for(auto& w:cars[1].phys.w){w.surface=3;w.ripple_height=999;}
    sample_wheel_contacts(course,cars,samples);
    auto& car=cars[0].phys;
    check(car.w[0].offset_x==300 && car.w[0].offset_y==-100 && car.w[0].offset_z==0,"Original front wheel projection");
    check(car.w[3].offset_x==-200 && car.w[3].offset_y==80,"Original rear wheel projection");
    check(samples[0].query_x==8300*16 && samples[0].query_y==2000*16 && samples[0].query_z==7900*16,"Physics/course axis conversion");
    for(unsigned j=0;j<4;++j){auto& w=car.w[j];auto& s=samples[j];
        check(s.height==25600 && w.ground_height==1400,"Original ground height smoothing");
        check(w.surface==4 && w.surface_detail==1 && w.ripple_amp==4096,"Surface material and speed saturation");
        int wave=(fixed_sin((s.query_x&0x1ff0)/2)+fixed_cos((s.query_z&0x1ff0)/2))/8;
        check(w.ripple_height==wave,"Original surface ripple");
        check(cars[1].phys.w[j].ground_height==800 && cars[1].phys.w[j].surface==3 && cars[1].phys.w[j].ripple_height==0,"Missing contact preserves ground state");
    }
    check(car.flags_3a==17 && cars[1].phys.flags_3a==1,"Contact flags preserve unrelated bits");
    put(course.geometry,324,3);car.fwd_speed=0;
    sample_wheel_contacts(course,cars,samples);
    check(car.flags_3a==1 && car.w[0].ripple_height==0 && car.w[0].ripple_amp==0,"Smooth stationary surface");
    check(car.w[0].ground_height==1550,"Repeated height smoothing");
    // Surface-query preparation must not recompute the vertical offsets from
    // the axes rebuilt at the end of the preceding body-pose pass.
    car.axis_x[2]=512;car.axis_y[2]=-256;
    for(unsigned j=0;j<4;++j)car.w[j].offset_z=17+int(j)*11;
    sample_wheel_contacts(course,cars,samples);
    for(unsigned j=0;j<4;++j){
        check(car.w[j].offset_z==17+int(j)*11,"Surface query advanced vertical wheel geometry");
        check(samples[j].query_y==(car.pos[2]+17+int(j)*11)*16,"Surface query lost preceding vertical offset");
    }
    car.axis_x[2]=car.axis_y[2]=0;
    for(unsigned frame=0;frame<128;++frame){
        auto actual=cars;
        for(unsigned i=0;i<actual.size();++i){auto& p=actual[i].phys;
            build_euler_basis(p.axis_x,p.axis_y,p.axis_z,int(frame)*3-192,128-int(frame)*2,int(frame)*31);
            p.fwd_speed=int(frame)*8137-500000;p.axle_side_speed[0]=int(frame)*237-18000;p.axle_side_speed[1]=-p.axle_side_speed[0];
            for(unsigned j=0;j<4;++j)p.w[j].offset_z=int(frame)*7+int(j)*19-300;
        }
        auto expected=actual;
        reference_build_wheel_surface_queries(expected.data(),int(expected.size()));
        sample_wheel_contacts(course,actual,samples);
        for(unsigned i=0;i<actual.size();++i)for(unsigned j=0;j<4;++j){
            const auto& a=actual[i].phys.w[j];const auto& e=expected[i].phys.w[j];
            check(a.offset_x==e.offset_x && a.offset_y==e.offset_y && a.offset_z==e.offset_z && a.ripple_amp==e.ripple_amp,"Original C wheel-query geometry mismatch");
            WheelContactSample query{};std::memcpy(&query,reference_wheel_query_storage+4+(i*4+j)*24,24);
            const auto& got=samples[i*4+j];
            check(got.query_x==query.query_x && got.query_y==query.query_y && got.query_z==query.query_z,"Original C wheel-query coordinates mismatch");
        }
    }
    SuspSpec spec{};spec.min_comp=-4096;spec.max_comp=4096;spec.k_spring=4096;spec.preload=10000;
    spec.d_pos_speed1=100;spec.d_pos_speed2=200;spec.d_pos_force1=100;spec.d_pos_force2=150;
    spec.d_neg_speed1=100;spec.d_neg_speed2=200;spec.d_neg_force1=100;spec.d_neg_force2=150;
    spec.d_pos_slope1=spec.d_neg_slope1=4096;spec.d_pos_slope2=spec.d_neg_slope2=2048;
    car.inv_dt=4096;int air=0;WheelPhys wheel{};
    check(solve_wheel_suspension(&car,&wheel,5000,&spec,&air)==-10000 && !wheel.grounded && air==1 && wheel.force_total==0,"Airborne spring unload");
    const int speeds[]={-250,-150,-50,0,50,150,250};const int damping[]={150,125,50,0,-50,-125,-150};
    for(unsigned j=0;j<7;++j){wheel={};wheel.comp=-speeds[j];int sum=solve_wheel_suspension(&car,&wheel,0,&spec,&air);
        check(wheel.grounded && wheel.comp_vel==speeds[j] && wheel.damper_f==damping[j] && sum==damping[j] && wheel.force_total==10000+damping[j],"Original piecewise damping");}
    wheel={};wheel.comp=-4096;spec.k_bump=4096;
    solve_wheel_suspension(&car,&wheel,-8192,&spec,&air);
    check(wheel.comp==-4096 && wheel.spring_f==8192,"Suspension travel clamp and bump stop");
    for(int y=-30000;y<=30000;y+=997)for(int x=-30000;x<=30000;x+=991){
        auto actual=atan2_short(x,y);auto reference=std::atan2(double(x),double(y))*4096/(2*std::acos(-1.0));
        auto error=std::remainder(actual-reference,4096.0);check(std::abs(error)<2,"Original atan octants");
        int nx=x*16384,ny=y*16384;
        while((unsigned(nx^(nx>>31))|unsigned(ny^(ny>>31)))>16383){nx>>=1;ny>>=1;}
        check(atan2_long(x*16384,y*16384)==atan2_short(nx,ny),"Long atan normalization");
    }
    CarSlot body{};auto& phys=body.phys;phys.f80=4096;phys.dt=4096;phys.inv_dt=4096;
    phys.cfg.susp_f.min_comp=phys.cfg.susp_r.min_comp=-1000;
    phys.cfg.susp_f.max_comp=phys.cfg.susp_r.max_comp=4096;
    phys.cfg.c10=phys.cfg.c12=1000;phys.cfg.c14=2048;
    build_euler_basis(phys.axis_x,phys.axis_y,phys.axis_z,0,0,0);
    check(phys.axis_x[1]==4096 && phys.axis_y[0]==4096 && phys.axis_z[2]==4096,"Original physics basis");
    phys.pos[2]=5000;step_suspension({&body,1},60);
    check(phys.airborne==1 && phys.vel[2]==-2508,"Airborne gravity integration");
    phys.pos[2]=0;step_suspension({&body,1},60);
    check(phys.airborne==0 && phys.w[0].grounded,"Landing state transition");
    phys.pitch_vel=20000;phys.roll_vel=-20000;step_suspension({&body,1},60);
    check(phys.pitch==512 && phys.roll==-512 && phys.pitch_vel==0 && phys.roll_vel==0,"Body angular limits");
    phys.pitch=phys.roll=0;build_euler_basis(phys.axis_x,phys.axis_y,phys.axis_z,0,0,0);
    phys.pos[2]=-2000;phys.vel[2]=-100;step_suspension({&body,1},60);
    check(phys.ground_mask==255 && phys.pos[2]==-1000 && phys.vel[2]==0,"Bottom-out height and velocity correction");
    phys.timer_0c=60;phys.body_pos[2]=100;phys.pos[2]=100;phys.yaw=0;
    const int pit_heading=1024;step_suspension({&body,1},60,{&pit_heading,1});
    check(phys.pos[2]==1328 && phys.vel[2]==0 && phys.yaw>0 && phys.yaw<1024,"Original pit lift and heading approach");
    body={};phys.dt=4096;phys.inv_dt=4096;phys.state=4;
    phys.pos[0]=123;phys.pos[1]=456;phys.pos[2]=2500;
    phys.cfg.c10=phys.cfg.c12=1000;phys.cfg.c14=2048;
    phys.cfg.inv_tire_radius[0]=phys.cfg.inv_tire_radius[1]=4096;phys.cfg.idle_rpm=800;
    phys.vel[0]=4096;phys.vel[1]=8192;phys.engine_speed=204800;
    phys.fwd_speed=8192;
    for(unsigned j=0;j<4;++j){phys.w[j].ground_height=j<2?1000:2000;phys.w[j].grounded=1;phys.w[j].long_slip=127;phys.w[j].smoke_timer=34;}
    build_euler_basis(phys.axis_x,phys.axis_y,phys.axis_z,0,0,0);
    car_update_body_pose(&phys);
    check(phys.body_pos[0]==123 && phys.body_pos[1]==456 && phys.body_pos[2]==1500 && phys.f76c==-512 && phys.f76e==0,"Original ground-derived body pose");
    step_body_pose({&body,1},60,true,3);
    check(phys.body_pos[2]==1500 && phys.fwd_speed==8192 && phys.side_speed==4096,"Body pose and local velocities");
    check(phys.rpm==3000 && phys.speedometer==4 && phys.w[0].spin_angle==81 && phys.w[3].spin_angle==81,"Original telemetry and wheel spin");
    check(phys.w[0].skid_volume==192 && phys.w[0].smoke==144,"Original skid feedback");
    phys.yaw=512;step_body_pose({&body,1},60,true,3);
    check(phys.f68c==20 && phys.f68e==320 && phys.f28==492,"Original yaw spring lag");
    for(unsigned option=0;option<3;++option){auto configured=body;configured.phys.f68c=configured.phys.f68e=0;
        step_body_pose({&configured,1},60,true,chase_view_yaw_gain(option));
        check(configured.phys.f68c==(option==0?60:120) && configured.phys.f68e==(option==0?960:1920),"Saved Chase View spring gain");
        check(configured.phys.yaw==phys.yaw && configured.phys.pos[0]==phys.pos[0],"Chase option changed physical heading/position");
    }
    bool bad_chase=false;try{chase_view_yaw_gain(3);}catch(const std::invalid_argument&){bad_chase=true;}check(bad_chase,"Invalid Chase View accepted");
    body={};phys.pos[0]=1000;phys.pos[1]=2000;phys.pos[2]=3000;phys.body_pos[0]=1000;phys.body_pos[1]=2000;phys.body_pos[2]=2500;
    phys.cfg.c418=100;phys.cfg.c18=400;phys.cfg.c1a=350;phys.course_sector=7;
    build_euler_basis(phys.axis_x,phys.axis_y,phys.axis_z,0,0,0);
    phys.cfg.c10=phys.cfg.c12=1000;phys.cfg.c14=2048;for(auto& w:phys.w){w.ground_height=2500;w.w0e=60;w.comp=20;w.skid_volume=10;}
    car_update_body_pose(&phys);CarModel pose_model;for(unsigned j=0;j<4;++j)pose_model.wheel_positions[j].z=j<2?800:-700;
    RaceCarPose pose;update_race_car_pose(pose,body,pose_model);
    check(pose.rotation==identity_rotation && pose.angles==ShortVector{0,0,0},"Render basis conversion");
    check(pose.position==LongVector{16000,48000,30400} && pose.ground_position==LongVector{16000,40000,30400},"Render position and rotated body offset");
    check(pose.wheels[0]==LongVector{9600,48640,43200} && pose.wheels[3]==LongVector{21600,48640,19200},"Suspended wheel world placement");
    check(body.track_pos==7 && pose.skid_level==1280 && body.wheel_place[0].pos.x==9600,"Render slot synchronization");
    phys.pos[0]+=10;update_race_car_pose(pose,body,pose_model);check(pose.delta==LongVector{160,0,0},"Render frame displacement");
    ArcadeCars original_cars(argv[1]);auto original=original_cars.load_pair(0);PrimitiveRenderer drawing;original.texture.upload_color(drawing,7,0x4014,0);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);drawing.submit({&clip,1});
    pose={};CourseView camera;camera.position={0,0,-0x200000};ModelDrawQueue queue;
    auto rendered=append_race_car_body(queue,original.model,pose,camera);queue.draw(drawing);
    auto first=drawing.read_display(0,0,320,240);unsigned lit=0;for(auto pixel:first.pixels)lit+=(pixel&0xffffff)!=0;
    check(rendered.triangles>0 && lit>20,"Physics pose car body rendering");
    const std::uint32_t clear[]={0x60000000,0,0x00f00140};drawing.submit(clear);
    pose.position={0x100000,0x200000,0x300000};for(unsigned j=0;j<3;++j)camera.position[j]+=pose.position[j];
    append_race_car_body(queue,original.model,pose,camera);queue.draw(drawing);
    check(first.pixels==drawing.read_display(0,0,320,240).pixels,"Race car camera-relative translation");
    pose={};phys={};phys.cfg.tire_radius[0]=original.model.front_radius;phys.cfg.tire_radius[1]=original.model.rear_radius;
    short widths[]={original.model.front_width,original.model.rear_width};std::memcpy(phys.cfg.pad48c,widths,sizeof(widths));
    for(unsigned j=0;j<4;++j){auto w=original.model.wheel_positions[j];pose.wheels[j]={int(w.x)*16,int(w.y)*16,int(w.z)*16};}
    auto cam_rotation=rotation_yxz(512,-128,0);camera.position=rotate_long(cam_rotation,{0,0,-0x100000});camera.rotation=matrix_transpose(cam_rotation);
    auto wheels_image=[&](unsigned lod){drawing.submit(clear);auto stats=append_race_car_wheels(queue,phys,pose,camera,lod);queue.draw(drawing);return std::pair{stats,drawing.read_display(0,0,320,240)};};
    const unsigned faces[]={31,23,15,11,1};for(unsigned lod=0;lod<5;++lod){auto frame=wheels_image(lod);check(frame.first.primitives==4*faces[lod] && frame.first.triangles>0,"Original race wheel LODs");}
    auto resting=wheels_image(0).second;phys.steer_angle=512;
    auto steering=wheels_image(0).second;check(resting.pixels!=steering.pixels,"Race wheel steering");
    phys.w[0].spin_angle=200;auto spinning=wheels_image(0).second;check(steering.pixels!=spinning.pixels,"Independent race wheel spin");
    pose.wheels[0][1]+=20000;auto compressed=wheels_image(0).second;check(spinning.pixels!=compressed.pixels,"Independent suspended wheel placement");
    phys={};phys.dt=4096;phys.cfg.rev_limit=6000;phys.cfg.idle_rpm=800;phys.f690=10000;phys.f694=2000;phys.rpm=3000;
    phys.throttle=4096;check(engine_torque(phys)==10000,"Full throttle torque");
    phys.throttle=0;check(engine_torque(phys)==-2000,"Engine braking");
    phys.throttle=2048;check(engine_torque(phys)==4000,"Part throttle torque");
    phys.throttle=4096;phys.rpm=6000;check(engine_torque(phys)==-2000,"Rev cut engages");
    phys.rpm=5600;check(engine_torque(phys)==-2000,"Rev cut hysteresis");phys.rpm=5499;check(engine_torque(phys)==10000,"Rev cut releases");
    phys.cfg.gear_count=5;phys.cfg.transmission=1;phys.drive_mode=DRIVE_RACE;phys.gear=1;phys.clutch_state=0;phys.engine_speed=100000;phys.cfg.c490=4096;
    for(auto& ratio:phys.cfg.gear_ratio)ratio=4096;
    step_gearbox(phys,{0,0,0,0},0,0);check(phys.engine_speed==100625,"Free engine integration");
    phys.clutch_state=1;phys.axle_fwd_speed[1]=100000;step_gearbox(phys,{0,0,1,0},0,0);
    check(phys.gear==2 && phys.clutch_state==3 && phys.shift_lock==1,"Manual upshift and clutch transition");
    step_gearbox(phys,{0,0,1,0},0,0);check(phys.gear==2 && phys.shift_lock==1,"Held shift does not repeat");
    step_gearbox(phys,{0,0,0,0},0,0);step_gearbox(phys,{0,0,-1,0},0,0);check(phys.gear==1,"Manual downshift after release");
    step_gearbox(phys,{1,0,0,0},0,0);check(phys.gear==0,"Reverse selection");
    phys.throttle_pedal=4096;step_gearbox(phys,{0,0,0,0},0,0);check(phys.gear==1,"Forward from reverse");
    phys={};phys.dt=1092;phys.cfg.mass=1000;phys.cfg.rev_limit=7000;phys.rpm=3000;phys.gear=1;phys.clutch_state=1;phys.throttle=4096;phys.f690=10000;
    phys.cfg.c444[1]=8192;phys.cfg.c444[0]=8192;for(auto& w:phys.w)w.force_total=1000;
    auto drive=calculate_drive_forces(phys,{0,1,0,0});check(drive.front==0 && drive.rear==20000 && drive.inverse_inertia==16777,"Rear drive torque and inverse inertia");
    phys.cfg.drivetrain=1;drive=calculate_drive_forces(phys,{0,1,0,0});check(drive.front==20000 && drive.rear==0,"Front drive torque");
    int split=2048;std::memcpy(reinterpret_cast<unsigned char*>(&phys.cfg)+0x424,&split,4);
    phys.cfg.drivetrain=3;drive=calculate_drive_forces(phys,{0,1,0,0});check(drive.front==10000 && drive.rear==10000,"Four-wheel drive torque split");
    phys.cfg.drivetrain=0;phys.gear=0;drive=calculate_drive_forces(phys,{0,1,0,0});check(drive.rear==-20000,"Reverse drive torque");
    drive=calculate_drive_forces(phys,{0,0,0,0});check(phys.clutch_state==0 && drive.front==0 && drive.rear==0,"Clutch disengages drive");
    short pedal=2048;std::memcpy(reinterpret_cast<unsigned char*>(&phys)+0x16,&pedal,2);std::memcpy(reinterpret_cast<unsigned char*>(&phys)+0x18,&pedal,2);
    phys.cfg.brake_torque_f=8000;phys.cfg.brake_torque_r=6000;phys.cfg.handbrake_torque_r=2000;phys.f69c=4096;
    drive=calculate_drive_forces(phys,{0,0,0,0});check(drive.front_brake==4000 && drive.rear_brake==5000 && (phys.axle_flags[0]&2) && (phys.axle_flags[1]&2),"Brake and handbrake torque");
    phys={};short curve_x[]={-4096,0,4096},curve_y[]={4096,0,4096};
    struct TireCurve {unsigned short count;signed char low,high;short* x;short* y;};
    TireCurve tire_curve{3,0,0,curve_x,curve_y};static_assert(sizeof(TireCurve)==12);
    auto bind_curves=[&]{std::memcpy(reinterpret_cast<unsigned char*>(&phys)+0x3ac,&tire_curve,sizeof(tire_curve));std::memcpy(reinterpret_cast<unsigned char*>(&phys)+0x3ec,&tire_curve,sizeof(tire_curve));};
    bind_curves();for(auto& w:phys.w)w.f18=1000;phys.axle_fwd_speed[0]=60000;phys.axle_fwd_speed[1]=15000;
    calculate_tire_forces(phys,30000);
    check(phys.front_drive_force==1000 && phys.front_resist_force==0 && phys.rear_drive_force==0 && phys.f6ec==-1000,"Slip-dependent traction and resistance");
    check(phys.w[0].long_slip==-64 && phys.w[2].long_slip==64 && phys.w[0].f20==2048,"Per-axle slip feedback");
    phys={};bind_curves();phys.dt=4096;phys.cfg.mass=1000;phys.cfg.rev_limit=7000;phys.rpm=3000;phys.gear=1;phys.clutch_state=1;phys.throttle=4096;phys.f690=4096;
    phys.cfg.c444[1]=4096;phys.cfg.c49c[1]=4;phys.cfg.c498[0]=phys.cfg.c498[1]=4096;phys.cfg.tire_radius[0]=phys.cfg.tire_radius[1]=4096;
    for(auto& w:phys.w)w.force_total=1000;
    calculate_tire_forces(phys,0);calculate_drive_forces(phys,{0,1,0,0});integrate_axle_speeds(phys,4096);
    check(phys.axle_fwd_speed[0]==0 && phys.axle_fwd_speed[1]==256,"Driven axle acceleration");
    phys.cfg.brake_torque_r=4096;pedal=2048;std::memcpy(reinterpret_cast<unsigned char*>(&phys)+0x18,&pedal,2);
    calculate_drive_forces(phys,{0,0,0,0});integrate_axle_speeds(phys,4096);check(phys.axle_fwd_speed[1]==128,"Axle brake deceleration");
    integrate_axle_speeds(phys,4096);integrate_axle_speeds(phys,4096);check(phys.axle_fwd_speed[1]==0,"Axle brake zero crossing clamp");
    phys={};phys.dt=4096;phys.drive_mode=DRIVE_RACE;phys.rear_drive_force=4096;
    build_euler_basis(phys.axis_x,phys.axis_y,phys.axis_z,0,0,0);integrate_body_velocity(phys,4096,0);
    check(phys.fwd_speed==256 && phys.vel[0]==0 && phys.vel[1]==256 && phys.vel[2]==0,"Longitudinal force to world velocity");
    phys={};phys.dt=4096;phys.drive_mode=DRIVE_RACE;phys.rear_drive_force=-4096;
    build_euler_basis(phys.axis_x,phys.axis_y,phys.axis_z,0,0,0);integrate_body_velocity(phys,4096,0);
    check(phys.fwd_speed==-256 && phys.vel[1]==-256,"Reverse body acceleration");
    phys={};phys.dt=4096;phys.drive_mode=DRIVE_RACE;phys.fwd_speed=128;phys.vel[1]=128;phys.f6ec=-4096;phys.axle_flags[1]=2;
    build_euler_basis(phys.axis_x,phys.axis_y,phys.axis_z,0,0,0);integrate_body_velocity(phys,4096,0);
    check(phys.fwd_speed==0 && phys.vel[1]==0,"Body braking to rest");
    phys={};phys.dt=4096;phys.drive_mode=DRIVE_RACE;phys.rear_drive_force=4096;phys.flag_698=1;
    build_euler_basis(phys.axis_x,phys.axis_y,phys.axis_z,0,0,0);integrate_body_velocity(phys,4096,0);
    check(phys.vel[0]==0 && phys.vel[1]==0,"Countdown prevents body motion");
    phys={};phys.dt=4096;phys.drive_mode=DRIVE_RACE;phys.front_cornering_force=4096;phys.cfg.c0c=4096;phys.cfg.c60=4096;phys.cfg.inv_mass=4096;
    build_euler_basis(phys.axis_x,phys.axis_y,phys.axis_z,0,0,0);integrate_body_velocity(phys,4096,0);
    check(phys.yaw_vel==256 && phys.f788==-4096 && phys.vel[0]==-256,"Lateral force to yaw and world velocity");
    phys.yaw_vel=4090;integrate_body_velocity(phys,4096,0);check(phys.yaw_vel==4096,"Yaw rate limit");
    phys.airborne=1;auto airborne_velocity=phys.vel[0];auto airborne_yaw=phys.yaw_vel;integrate_body_velocity(phys,4096,0);
    check(phys.yaw_vel==airborne_yaw && phys.f788==0 && phys.vel[0]==airborne_velocity,"Airborne tires do not steer body");
    phys={};short side_x[]={0,4096},side_y[]={0,4096},scale_y[]={4096,4096};TireCurve side_curve{2,0,0,side_x,side_y},scale_curve{2,0,0,side_x,scale_y};
    std::memcpy(phys.cfg.lat_scale_curve_f,&scale_curve,sizeof(scale_curve));std::memcpy(phys.cfg.lat_scale_curve_r,&scale_curve,sizeof(scale_curve));
    std::memcpy(phys.cfg.lat_curve_f,&side_curve,sizeof(side_curve));std::memcpy(phys.cfg.lat_curve_r,&side_curve,sizeof(side_curve));
    phys.fwd_speed=10000;phys.axle_fwd_speed[0]=phys.axle_fwd_speed[1]=10000;phys.axle_side_speed[0]=8000;phys.axle_side_speed[1]=-8000;
    for(auto& w:phys.w)w.f1c=4096;
    calculate_lateral_forces(phys);check(phys.lat_force[0]==2000 && phys.lat_force[1]==-2000,"Signed lateral tire forces");
    for(auto& w:phys.w)w.surface=4;calculate_lateral_forces(phys);check(phys.lat_force[0]==1598 && phys.lat_force[1]==-1598,"Original off-road grip scaling");
    std::memcpy(reinterpret_cast<unsigned char*>(&phys.cfg)+0x1c0,&side_curve,sizeof(side_curve));phys.slip_weight[0]=4096;phys.steer_angle=512;
    for(auto& w:phys.w){w.w32=4096;w.f18=4096;}
    calculate_lateral_forces(phys);check(phys.front_cornering_force==1024,"Steering slip-angle cornering force");
    std::cout<<"PASS: original wheel contact and suspension, surface conversion, damping, atan octants, gravity, landing, body limits and pit lift\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
