/* Per-frame render pose of a car: both physics poses converted, then shifted by the rotated
 * body offset, and the wheel positions placed from their suspension offsets. */
#include <sys/types.h>
#include <libgte.h>
#include "vector_math.h"
#include "car_pose.h"
#include "car_physics.h"

#define FIELD_OFFSET(type, field) ((unsigned long)&((type *)0)->field)

typedef struct {
    Vec3i pos;
    SVECTOR offset;
    int f14;
} WheelPlacement;

typedef struct {
    char header_padding[20];
    int f014;
    char before_phys_padding[16];
    CarPhys phys;
    char before_wheel_placement_padding[0x7e8 - 40 - sizeof(CarPhys)];
    WheelPlacement wheel[4];
    char after_wheel_placement_padding[0x8ae - 0x848];
    short f8ae;
    char before_render_pose_padding[4];
    RenderPose pose[2];
    Vec3i old_pos;
    Vec3i delta;
} Car;

void rotation_from_matrix(SVECTOR *, MATRIX *);

void update_car_render_pose(Car *car)
{
    CarPhys *phys;

    car->f014 = car->phys.course_sector;
    car->old_pos = car->pose[0].pos;
    physics_to_render_pose(&car->pose[0], (PhysicsPose *)&car->phys.pos);
    physics_to_render_pose(&car->pose[1], (PhysicsPose *)&car->phys.body_pos);
    rotation_from_matrix(&car->pose[0].rot, (MATRIX *)car->pose[0].m);
    __asm__ volatile (
        ".set noreorder
	"
        "addiu %1,%0,%4
	"
        "lw $2,%3(%0); lw $3,%2(%0); subu $2,$0,$2; lw $4,%2+4(%0)
	"
        "ctc2 $3,$0; lw $3,%2+8(%0); ctc2 $4,$1; lw $4,%2+12(%0)
	"
        "ctc2 $3,$2; lw $3,%2+16(%0); ctc2 $4,$3; ctc2 $3,$4
	"
        "move $14,$0; mtc2 $14,$0; mtc2 $2,$1
	"
        "nop; nop; c2 0x406012
	"
        "lw $13,%5(%0); lw $12,%5+4(%0); lw $11,%5+8(%0)
	"
        "mfc2 $6,$25; mfc2 $7,$26; mfc2 $8,$27
	"
        "sra $6,$6,8; sra $7,$7,8; sra $8,$8,8
	"
        "addiu $9,%0,%6; addiu $5,%0,%7; move $10,$0
	"
        "lw $2,%5+40(%0); lw $3,%5+44(%0); lw $4,%5+48(%0)
	"
        "addu $13,$13,$6; addu $12,$12,$7; addu $11,$11,$8
	"
        "addu $2,$2,$6; addu $3,$3,$7; addu $4,$4,$8
	"
        "sw $13,%5(%0); sw $12,%5+4(%0); sw $11,%5+8(%0)
	"
        "sw $2,%5+40(%0); sw $3,%5+44(%0); sw $4,%5+48(%0)
	"
        "1:
	"
        "lh $3,4($9); lh $2,14($9); nop; subu $2,$2,$3; sh $2,14($5)
	"
        "lwc2 $0,12($5); lwc2 $1,16($5); nop; nop; c2 0x406012
	"
        "mfc2 $6,$25; mfc2 $7,$26; mfc2 $8,$27
	"
        "sra $2,$6,8; addu $6,$13,$2
	"
        "sra $2,$7,8; addu $7,$12,$2
	"
        "sra $2,$8,8; addu $8,$11,$2
	"
        "addiu $9,$9,68; sw $6,0($5); sw $7,4($5); sw $8,8($5)
	"
        "addiu $10,$10,1; slti $2,$10,4; bne $2,$0,1b; addiu $5,$5,24
	"
        ".set reorder"
        : "=r"(car), "=r"(phys)
        : "i"(FIELD_OFFSET(Car, pose[0].m)), "i"(FIELD_OFFSET(Car, phys.cfg.c418)),
          "i"(FIELD_OFFSET(Car, phys)), "i"(FIELD_OFFSET(Car, pose[0].pos)),
          "i"(FIELD_OFFSET(Car, phys.w)), "i"(FIELD_OFFSET(Car, wheel)),
          "0"(car)
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11",
          "$12", "$13", "$14", "memory");
    vector_subtract(&car->delta.x, &car->pose[0].pos.x, &car->old_pos.x);
    car->f8ae = (phys->w[0].skid_volume + phys->w[1].skid_volume +
                 phys->w[2].skid_volume + phys->w[3].skid_volume) * 32;
}
