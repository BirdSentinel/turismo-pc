#ifndef GTOS_STATE_H
#define GTOS_STATE_H

#ifdef VERSION_EU
#define GTOS_STATE_FRAME_RATE 50
#else
#define GTOS_STATE_FRAME_RATE 60
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
#define GTOS_STATE_MAGIC 0x47546f73
#else
#define GTOS_STATE_MAGIC 0x47544f53
#endif

typedef struct {
    int magic;
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned char data[0xb394];
#else
    unsigned char data[0xb390];
#endif
    int checksum;
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned char pad[0x24];
#else
    unsigned char pad[0x28];
#endif
} GtosSpuState;

#endif
