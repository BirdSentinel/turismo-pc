#ifndef MODEL_LOD_H
#define MODEL_LOD_H

/* A model's levels of detail, nearest first: each level's switch distance
   (squared once, when its model set loads) and its model. */
typedef struct {
    int dist;
    void *model;
} ModelLod;

typedef struct {
    unsigned short count;
    ModelLod lods[1];
} ModelLodTable;

#endif
