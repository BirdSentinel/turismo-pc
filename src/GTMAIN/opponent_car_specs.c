extern unsigned short g_gtmain_ai_car_packed_base[];
extern char g_gtmain_car_specs[];
void *find_car_spec_record(int, char *, int);
void build_car_spec_from_parts(char *, void *, char *);

void build_opponent_car_specs(char *a0, int a1)
{
    int i;
    for (i = 1; i < 6; i++) {
        void *p = find_car_spec_record(g_gtmain_ai_car_packed_base[i] & 0x1ff, a0, a1);
        build_car_spec_from_parts(g_gtmain_car_specs + i * 386, p, a0);
    }
}
