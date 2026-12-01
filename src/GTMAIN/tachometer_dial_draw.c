struct GraphSection {
    short labelX, labelY;
    unsigned int tick_inner_xy, band_inner_xy, band_outer_xy;
};

struct Graph {
    char pad[6];
    short count;
    short split;
    short reserved;
    struct GraphSection sections[1];
};

struct GraphState {
    char pad[2344];
    struct Graph graph;
};

struct GraphLine {
    unsigned int tag, color;
    unsigned int xy[2];
};

struct GraphQuad {
    unsigned int tag, color;
    unsigned int xy[4];
};

extern unsigned int *g_gtmain_prim_alloc_ptr;
void font_printf(int, int, int, char *, ...);
void font_set_face(int);
void font_set_tint(int);

#define LINK(ot, p) { \
    unsigned int link, sh = (unsigned int)(p) << 8; \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(link) : "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(link), "r"(p) : "memory"); \
}

void draw_tachometer_dial(unsigned int *ot, int x, int y, struct GraphState *state)
{
    struct Graph *graph = &state->graph;
    unsigned int origin = (y << 16) | x;
    int i = 0;
    int count = graph->count;
    struct GraphLine *line = (struct GraphLine *)g_gtmain_prim_alloc_ptr;
    struct GraphQuad *quad;
    int split;

    for (; i < count; i++, line++) {
        line->tag = 0x03000000;
        if ((i & 3) == 0)
            line->color = 0x40ffffff;
        else
            line->color = 0x40c0c0c0;
        line->xy[0] = origin + graph->sections[i].tick_inner_xy;
        line->xy[1] = origin + graph->sections[i].band_inner_xy;
        LINK(ot, line);
    }
    quad = (struct GraphQuad *)line;
    split = graph->split;
    for (i = 0; i < count - 1; i++, quad++) {
        quad->tag = 0x05000000;
        if (i < split)
            quad->color = 0x28000000;
        else
            quad->color = 0x28000080;
        quad->xy[0] = origin + graph->sections[i].band_inner_xy;
        quad->xy[1] = origin + graph->sections[i].band_outer_xy;
        quad->xy[2] = origin + graph->sections[i + 1].band_inner_xy;
        quad->xy[3] = origin + graph->sections[i + 1].band_outer_xy;
        LINK(ot, quad);
    }
    g_gtmain_prim_alloc_ptr = (unsigned int *)quad;
    font_set_face(0);
    font_set_tint(0x808080);
    count = graph->count;
    for (i = 0; i < count; i += 4) {
        int labelX = x + graph->sections[i].labelX;
        if (i < 40)
            labelX -= 3;
        else
            labelX -= 7;
        font_printf((int)ot, labelX, y + graph->sections[i].labelY - 3, "%d", i / 4);
    }
}
