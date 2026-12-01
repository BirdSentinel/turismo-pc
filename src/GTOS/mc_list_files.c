void *mc_format_path_gtos(char *, char *);
void *firstfile();
void *nextfile();

int mc_list_files(char *a0)
{
    char buf[32];
    register int n __asm__("$17") = 0;
    register char *p __asm__("$16") = a0;
    if (firstfile(mc_format_path_gtos(buf, "*"), p) == p) {
        do {
            n++;
            p += 40;
        } while (nextfile(p) == p);
    }
    return n;
}
