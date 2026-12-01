#include "car_physics.h"
#include "gt_phys_math.h"
#include "input_stream.h"

extern short start_countdown_seconds;
extern int g_gtmain_slipstream_min_drag_q12;
extern char g_gtmain_p1_pad_state[];

void decode_car_controls(void *, PlayerPad *, int, struct InputStream *);
void car_set_pedal_levels();
void car_set_ai_pedal_flags();
void car_clear_pedal_flags();
void car_update_ai();
int curve_eval_i32();
void update_car_wheel_loads();
void update_car_slip_angles();
void step_car_dynamics();
void car_update_time_step();
void car_update_player_controls();
void car_cache_step_deltas();
int crt_memset();

static __inline__ int update_slipstream(CarPhys *phys)
{
    if (phys->slipstream_in != 0) {
        phys->slipstream += (phys->slipstream_in * (*(int *)0x1f800000 / 16)) / 4096;
        if (phys->slipstream > 4096) {
            phys->slipstream = 4096;
        }
    } else {
        phys->slipstream -= *(int *)0x1f800000 / 64;
        if (phys->slipstream < 0) {
            phys->slipstream = 0;
        }
    }
    return FMUL32(4096 - g_gtmain_slipstream_min_drag_q12, 4096 - phys->slipstream) + g_gtmain_slipstream_min_drag_q12;
}

void update_car_physics(CarSlot *cars, int count)
{
    int ctrl_buf[4];
    int i;
    int flag;

    flag = start_countdown_seconds != 0;
    for (i = 0; i < count; i++) {
        CarSlot *slot = &cars[i];
        CarPhys *phys = &slot->phys;
        slot->phys.flag_698 = flag;
        if (slot->phys.timer_22 != 0) {
            slot->phys.timer_22--;
        }
        if (phys->timer_0c != 0) {
            phys->timer_0c--;
        }
        if (phys->timer_7ad != 0 && phys->timer_7ad != 0xff) {
            phys->timer_7ad--;
        }
        car_update_time_step(phys);
    }

    for (i = 0; i < count; i++) {
        CarSlot *slot = &cars[i];
        CarPhys *phys = &slot->phys;
        CarCfg *cfg = &slot->phys.cfg;
        int spd, q;

        *(int *)0x1f800000 = slot->phys.dt;
        spd = slot->phys.fwd_speed;
        if (spd < 0) {
            spd = -spd;
        }
        spd >>= 5;
        q = (spd * spd) / 4096;
        q = (update_slipstream(phys) * q) / 4096;
        phys->drag_force = (q * cfg->drag_k) / 4096;
        if (phys->fwd_speed >= 0) {
            phys->drag_force = -phys->drag_force;
        }
        phys->downforce_f = (q * cfg->downforce_k_f) / 4096;
        phys->downforce_r = (q * cfg->downforce_k_r) / 4096;
    }

    for (i = 0; i < count; i++) {
        CarSlot *slot = &cars[i];
        CarPhys *phys;
        slot->phys.f690 = curve_eval_i32((char *)slot + 0x230, slot->phys.engine_speed);
        phys = &slot->phys;
        phys->f694 = ({ long long _p = (long long)(int)(*(int *)((char *)slot + 0x2c0)) * (int)(slot->phys.engine_speed); if (_p < 0) _p += 4095; (int)(_p >> 12); });
    }

    update_car_wheel_loads(cars, count);
    update_car_slip_angles(cars, count);

    for (i = 0; i < count; i++) {
        CarPhys *phys = &cars[i].phys;
        switch (cars[i].ctrl_type) {
        case CAR_CTRL_NONE:
            crt_memset(ctrl_buf, 0, 12);
            break;
        case CAR_CTRL_PLAYER1:
            decode_car_controls(ctrl_buf, (PlayerPad *)g_gtmain_p1_pad_state, 1, cars[i].input);
            break;
        case CAR_CTRL_PLAYER2:
            decode_car_controls(ctrl_buf, (PlayerPad *)g_gtmain_p1_pad_state + 2, 0, cars[i].input);
            break;
        case CAR_CTRL_REPLAY_ONCE:
            if (input_stream_ended(cars[i].input) == 0) {
                goto replay_pad;
            }
            cars[i].flags &= ~1;
            break;
        case CAR_CTRL_REPLAY:
        replay_pad:
            decode_car_controls(ctrl_buf, (PlayerPad *)g_gtmain_p1_pad_state + 1, 2, cars[i].input);
            break;
        }
        *(int *)0x1f800000 = phys->dt;
        switch (phys->state) {
        case 0:
            if (phys->drive_mode == DRIVE_RACE || phys->timer_0c != 0) {
                car_update_player_controls(phys, ctrl_buf, i);
            } else {
                car_update_ai(phys, ctrl_buf, i);
            }
            car_set_pedal_levels(phys, ctrl_buf);
            break;
        case 2:
            car_update_ai(phys, 0, i);
            car_set_ai_pedal_flags(phys);
            break;
        case 4:
            car_clear_pedal_flags(phys);
            break;
        }
    }

    step_car_dynamics(cars, count);
    car_cache_step_deltas(cars, count);
}
