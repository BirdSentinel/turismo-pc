/* Finds a name in a null-terminated list of strings. */
int strcmp(const char *, const char *);

int string_list_index(const char **list, const char *name)
{
    int i;

    for (i = 0; list[i] != 0; ++i) {
        if (strcmp(list[i], name) == 0)
            return i;
    }
    return -1;
}
