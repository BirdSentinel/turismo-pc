/* Memory card file list: fills one kernel directory entry per file on the selected card. */
#include <sys/types.h>
#include <libapi.h>

extern const char file_search_glob[4];

char *mc_format_path_gtmenu(char *, char *);

static int mc_list_files_gtmain(struct DIRENTRY *dir)
{
    char path[32];
    register int count __asm__("$17") = 0;
    register struct DIRENTRY *entry __asm__("$16") = dir;
    if (firstfile(mc_format_path_gtmenu(path, (char *)file_search_glob), entry) == entry) {
        do {
            count++;
            entry++;
        } while (nextfile(entry) == entry);
    }
    return count;
}
asm("\t.globl\tmc_list_files\nmc_list_files = mc_list_files_gtmain\n");
