struct CarInfTableEntry {
    int off;
    int b;
    int c;
};
struct CarInfDbHeader {
    int pad[4];
    struct CarInfTableEntry ents[39];
};
int carinf_filename(void);
int carinf_size(void);
struct CarInfDbHeader *cd_load_file_retry(int, int, int, int);
void carinf_relocate_table(char *);

struct CarInfDbHeader *load_carinf_db(int dest_buf)
{
    int a = carinf_filename();
    int b = carinf_size();
    struct CarInfDbHeader *p = cd_load_file_retry(a, dest_buf, 0, b);

    if (p != 0) {
        int i;
        for (i = 0; i < 39; i++) {
            carinf_relocate_table((char *)p + p->ents[i].off);
        }
    }
    return p;
}
