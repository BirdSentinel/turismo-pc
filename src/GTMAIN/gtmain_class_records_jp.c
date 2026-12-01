/* Benchmark finish times, indexed by class and circuit. */
static int k_gtmain_arcade_class_a_times[8] = { 66983, 95054, 74362, 59751, 83318, 82085, 95860, 136574 };
static int k_gtmain_arcade_class_b_times[8] = { 65546, 93856, 74327, 58468, 82972, 79597, 92615, 135423 };
static int k_gtmain_arcade_class_c_times[8] = { 64503, 89688, 70776, 56217, 80624, 78998, 91491, 129578 };
int *g_gtmain_arcade_class_times_ptrs[3] = { k_gtmain_arcade_class_a_times, k_gtmain_arcade_class_b_times, k_gtmain_arcade_class_c_times };

extern char *g_gtmain_arcade_class_a_cars[], *g_gtmain_arcade_class_b_cars[], *g_gtmain_arcade_class_c_cars[];
char **g_gtmain_arcade_class_pools_ptrs[4] = { g_gtmain_arcade_class_a_cars, g_gtmain_arcade_class_b_cars, g_gtmain_arcade_class_c_cars, 0 };
#if !defined(VERSION_US) && !defined(VERSION_EU)
unsigned char g_gtmain_selectable_lap_counts[12] = { 1, 2, 3, 5, 7, 10, 15, 20, 30 };
#endif
