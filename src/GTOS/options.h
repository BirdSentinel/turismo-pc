#ifndef OPTIONS_H
#define OPTIONS_H

/* The settings the option screen edits; the Western builds hold two more bytes before vibration. */
struct Options {
    short view_volume;
    unsigned char after_view_volume_padding[2];
    unsigned char course_map;
    unsigned char view_position;
    unsigned char chase_view;
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned char before_vibration_padding[7];
#else
    unsigned char before_vibration_padding[5];
#endif
    unsigned char vibration;
    unsigned char music;
    unsigned char effect;
    unsigned char after_effect_padding[2];
    unsigned char laps;
    unsigned char between_laps_and_handicap_gap;
    unsigned char handicap;
    unsigned char between_handicap_and_tire_damage_gap[6];
    unsigned char tire_damage;
    unsigned char before_laps_copy_gap;
    unsigned char laps_copy;
    unsigned char between_laps_copy_and_handicap_copy_gap[2];
    unsigned char handicap_copy;
    unsigned char between_handicap_copy_and_tire_damage_copy_gap[6];
    unsigned char tire_damage_copy;
};

#endif
