typedef struct {
    char lead_padding[12];
    unsigned short f0c;
    char pad0e[72 - 14];
    short f48[2];
    char pad4c[80 - 76];
    short f50[2];
    char before_inv_mass_padding[448 - 84];
    int inv_mass;
    char before_pause_flag_padding[1688 - 452];
    unsigned char f698;
    char before_airborne_padding;
    signed char f69a;
    char pad69b[5];
    unsigned char drive_mode;
    char before_world_vel_padding[15];
    int world_vel[2];
    int vertical_vel;
    int f6bc[2];
    char before_slip_weights_padding[1776 - 1732];
    int slip_weights;
    int between_slip_and_axle_reserved;
    int axle_flags_pair;
    int f6fc;
    int f700;
    char before_local_accel_padding[1924 - 1796];
    int f784[2];
    char pad78c[1948 - 1932];
    int f79c;
    char before_external_force_padding[1976 - 1952];
    int external_force[2];
} CarVel;

#define SPAD_DT (*(int *)0x1f800000)
#define DIV4096(x) ({ int _t = (x); if (_t < 0) _t += 4095; _t >> 12; })
#define MUL_FX12(a, b) ({ long long _p = (long long)(a) * (b); if (_p < 0) _p += 4095; (int)(_p >> 12); })
#define MUL_FX16(a, b) ({ long long _p = (long long)(a) * (b); if (_p < 0) _p += 65535; (int)(_p >> 16); })

void car_integrate_world_velocity(CarVel *car)
{
    if (car->f698 != 0 || car->f0c != 0 || car->drive_mode == 7) {
        car->f79c = 0;
        car->f700 = 0;
        car->world_vel[0] = 0;
        car->world_vel[1] = 0;
        return;
    }
    if (car->f69a == 0) {
        if (car->slip_weights == 0 && (unsigned int)(car->f6bc[0] + 1137) < 2275 && (car->axle_flags_pair & 0x202) != 0) {
            car->f700 = 0;
            car->world_vel[0] = 0;
            car->world_vel[1] = 0;
            car->f79c = 0;
            car->f784[0] = 0;
            car->f784[1] = 0;
            car->f6bc[0] = 0;
            car->f6bc[1] = 0;
        } else {
            int dx = MUL_FX16(car->f784[0], SPAD_DT);
            int dy = MUL_FX16(car->f784[1], SPAD_DT);
            int i;
            for (i = 0; i < 2; i++) {
                car->world_vel[i] += DIV4096(dx * car->f48[i]) + DIV4096(dy * car->f50[i]);
            }
        }
    }
    if (car->external_force[0] != 0 || car->external_force[1] != 0) {
        int i;
        for (i = 0; i < 2; i++) {
            car->world_vel[i] += MUL_FX16(MUL_FX12(car->external_force[i], car->inv_mass), SPAD_DT);
        }
    }
}
