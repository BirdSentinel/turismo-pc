#ifndef GTMENU_CAR_DB_H
#define GTMENU_CAR_DB_H

/* The car database (car_db_get_table(13)): a names table and one entry per car. An entry
   begins with its car code, the maker's letter first; drivetrain is 0..4 for FR, FF, 4WD,
   MR, RR. A name is a table number in the high half and a string number in the low half.
   Length is in mm, displacement in cc, power in ps; suspension[0] is the front. The Western
   builds index their own name tables where Japan keeps names. */
struct CarNames {
    int count;
    unsigned char *tab[1];
};

struct CarDbEntry {
    char code[16];
    unsigned char after_code_gap[74];
    unsigned short mass;
    unsigned char after_mass_gap[46];
    unsigned char drivetrain;
    unsigned char after_drivetrain_gap[249];
    int price;
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned int model_name;
    unsigned int suffix_name;
    unsigned char before_length_gap[4];
    unsigned short length;
    unsigned short displacement;
    unsigned short power;
    unsigned short power_rpm;
    unsigned short torque;
    unsigned short torque_rpm;
    signed char dealer_code;
    unsigned char flag;
    unsigned char after_flag_padding;
    unsigned char aspiration;
    unsigned char valvetrain;
    unsigned char engine_layout;
    unsigned char suspension[2];
#else
    unsigned char before_model_name_gap[4];
    unsigned int model_name;
    unsigned char after_model_name_gap[4];
    unsigned int suffix_name;
    unsigned int aspiration_name;
    unsigned int valvetrain_name;
    unsigned int suspension_name[2];
    unsigned int engine_layout_name;
    unsigned char before_length_gap[4];
    unsigned short length;
    unsigned short displacement;
    unsigned short power;
    unsigned short power_rpm;
    unsigned short torque;
    unsigned short torque_rpm;
    signed char dealer_code;
    unsigned char flag;
    unsigned char tail_padding[2];
#endif
};

struct CarDb {
    unsigned char header_padding[14];
    unsigned short count;
    struct CarNames *names;
    unsigned char before_entries_padding[4];
    struct CarDbEntry entries[1];
};

struct CarDb *car_db_get_table(int);
unsigned char *string_table_nth(unsigned char *, int);

static __inline__ const char *car_name_string(struct CarDb *db, unsigned int key)
{
    return (const char *)string_table_nth(db->names->tab[key >> 16], key & 0xffff) + 1;
}

#endif
