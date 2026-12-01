int car_db_get_table();

typedef struct {
    unsigned short car_code;
    unsigned short after_code_reserved;
    unsigned short part_04;
    unsigned short part_06;
    unsigned short part_08;
    unsigned short part_0a;
    unsigned short after_clutch_reserved;
    unsigned short part_0e;
    unsigned short part_10;
    unsigned short part_12;
    unsigned short part_14;
    unsigned short part_16;
    unsigned short part_18;
    unsigned short part_1a;
    unsigned short part_1c;
    unsigned short part_1e;
    unsigned short part_20;
    unsigned short part_22;
    unsigned short part_24;
    unsigned short part_26;
    unsigned short part_28;
    unsigned short part_2a;
    unsigned short part_2c;
} CarParts;

#if defined(VERSION_US) || defined(VERSION_EU)
#define PART_TAIL_VAR int tail[2]
#else
#define PART_TAIL_VAR int tail[3]
#endif

typedef struct { int pad[4]; int price; int tail[3]; } Part1E;
typedef struct { int pad[5]; int price; int tail[2]; } Part0F;
typedef struct { int pad[2]; int price; int tail[3]; } BrakePartRecord;
typedef struct { int pad[4]; int price; int tail[2]; } BrakeControllerPartRecord;
typedef struct { int pad[3]; int price; PART_TAIL_VAR; } ClutchPartRecord;
typedef struct { int pad[5]; int price; PART_TAIL_VAR; } ComputerPartRecord;
typedef struct { int pad[5]; int price; int tail[2]; } DisplacementPartRecord;
typedef struct { int pad[2]; int price; PART_TAIL_VAR; } FlywheelPartRecord;
typedef struct { int pad[14]; int price; PART_TAIL_VAR; } TransmissionPartRecord;
typedef struct { int pad[5]; int price; PART_TAIL_VAR; } IntercoolerPartRecord;
typedef struct { int pad[1]; int price; int tail[3]; } WeightReductionPartRecord;
typedef struct { int pad[6]; int price; PART_TAIL_VAR; } Part1A;
typedef struct { int pad[5]; int price; int tail[3]; } Part1B;
typedef struct { int pad[5]; int price; int tail[2]; } Part1C;
typedef struct { int pad[2]; int price; PART_TAIL_VAR; } Part1D;
typedef struct { int pad[11]; int price; PART_TAIL_VAR; } TurboPartRecord;
typedef struct { int pad[2]; int price; PART_TAIL_VAR; } Part1F;
typedef struct { int pad[2]; int price; PART_TAIL_VAR; } RearStabilizerPartRecord;
typedef struct { int pad[15]; int price; PART_TAIL_VAR; } SuspensionPartRecord;
typedef struct { int pad[2]; int price; PART_TAIL_VAR; } TirePartRecord;

int car_fitted_parts_value(CarParts *car)
{
    int total;

    total = 0;
    if (car->part_22 != 0) {
        Part1E *p = (Part1E *)((char *)car_db_get_table(0x1e) + 0x18);
        p += car->part_22 - 1;
        total += p->price;
    }
    if (car->part_04 != 0) {
        Part0F *p = (Part0F *)((char *)car_db_get_table(0x0f) + 0x18);
        p += car->part_04 - 1;
        total += p->price;
    }
    if (car->part_06 != 0) {
        BrakePartRecord *p = (BrakePartRecord *)((char *)car_db_get_table(0x10) + 0x18);
        p += car->part_06 - 1;
        total += p->price;
    }
    if (car->part_08 != 0) {
        BrakeControllerPartRecord *p = (BrakeControllerPartRecord *)((char *)car_db_get_table(0x11) + 0x18);
        p += car->part_08 - 1;
        total += p->price;
    }
    if (car->part_0a != 0) {
        ClutchPartRecord *p = (ClutchPartRecord *)((char *)car_db_get_table(0x12) + 0x18);
        p += car->part_0a - 1;
        total += p->price;
    }
    if (car->part_0e != 0) {
        ComputerPartRecord *p = (ComputerPartRecord *)((char *)car_db_get_table(0x14) + 0x18);
        p += car->part_0e - 1;
        total += p->price;
    }
    if (car->part_10 != 0) {
        DisplacementPartRecord *p = (DisplacementPartRecord *)((char *)car_db_get_table(0x15) + 0x18);
        p += car->part_10 - 1;
        total += p->price;
    }
    if (car->part_12 != 0) {
        FlywheelPartRecord *p = (FlywheelPartRecord *)((char *)car_db_get_table(0x16) + 0x18);
        p += car->part_12 - 1;
        total += p->price;
    }
    if (car->part_14 != 0) {
        TransmissionPartRecord *p = (TransmissionPartRecord *)((char *)car_db_get_table(0x17) + 0x18);
        p += car->part_14 - 1;
        total += p->price;
    }
    if (car->part_16 != 0) {
        IntercoolerPartRecord *p = (IntercoolerPartRecord *)((char *)car_db_get_table(0x18) + 0x18);
        p += car->part_16 - 1;
        total += p->price;
    }
    if (car->part_18 != 0) {
        WeightReductionPartRecord *p = (WeightReductionPartRecord *)((char *)car_db_get_table(0x19) + 0x18);
        p += car->part_18 - 1;
        total += p->price;
    }
    if (car->part_1a != 0) {
        Part1A *p = (Part1A *)((char *)car_db_get_table(0x1a) + 0x18);
        p += car->part_1a - 1;
        total += p->price;
    }
    if (car->part_1c != 0) {
        Part1B *p = (Part1B *)((char *)car_db_get_table(0x1b) + 0x18);
        p += car->part_1c - 1;
        total += p->price;
    }
    if (car->part_1e != 0) {
        Part1C *p = (Part1C *)((char *)car_db_get_table(0x1c) + 0x18);
        p += car->part_1e - 1;
        total += p->price;
    }
    if (car->part_20 != 0) {
        Part1D *p = (Part1D *)((char *)car_db_get_table(0x1d) + 0x18);
        p += car->part_20 - 1;
        total += p->price;
    }
    if (car->part_2c != 0) {
        TurboPartRecord *p = (TurboPartRecord *)((char *)car_db_get_table(0x23) + 0x18);
        p += car->part_2c - 1;
        total += p->price;
    }
    if (car->part_24 != 0) {
        Part1F *p = (Part1F *)((char *)car_db_get_table(0x1f) + 0x18);
        p += car->part_24 - 1;
        total += p->price;
    }
    if (car->part_26 != 0) {
        RearStabilizerPartRecord *p = (RearStabilizerPartRecord *)((char *)car_db_get_table(0x20) + 0x18);
        p += car->part_26 - 1;
        total += p->price;
    }
    if (car->part_28 != 0) {
        SuspensionPartRecord *p = (SuspensionPartRecord *)((char *)car_db_get_table(0x21) + 0x18);
        p += car->part_28 - 1;
        total += p->price;
    }
    if (car->part_2a != 0) {
        TirePartRecord *p = (TirePartRecord *)((char *)car_db_get_table(0x22) + 0x18);
        p += car->part_2a - 1;
        total += p->price;
    }
    return total;
}
