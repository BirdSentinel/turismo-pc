int strcmp(const char *, const char *);

struct CarDbSectionEntry {
    int offset;
    int other[2];
};

struct CarDbGroupEntry {
    unsigned short nameIndex;
    char pad[32];
    unsigned short flag;
    char rest[72];
};

struct EntryList {
    char pad[14];
    unsigned short count;
    char rest[8];
    struct CarDbGroupEntry entries[1];
};

struct NameEntry {
#if defined(VERSION_US) || defined(VERSION_EU)
    char name[424];
#else
    char name[448];
#endif
};

struct NameList {
    char pad[24];
    struct NameEntry entries[1];
};

int db_find_entry_by_name(const char *name, void *data, int group, int checkFlag)
{
    char *base = data;
    struct CarDbSectionEntry *groups = (struct CarDbSectionEntry *)(base + 16);
    struct EntryList *list;
    struct NameEntry *names;
    struct CarDbGroupEntry *entries;
    int count;
    int i = 0;

    list = (struct EntryList *)(base + groups[group].offset);
    base += *(int *)(base + 172);
    names = ((struct NameList *)base)->entries;
    count = list->count;
    entries = list->entries;
    for (; i < count; i++) {
        struct CarDbGroupEntry *entry = (struct CarDbGroupEntry *)(i * sizeof(*entries) + (unsigned long)entries);
        int index = entry->nameIndex;

        if (index != 0 && strcmp(names[index - 1].name, name) == 0) {
            if (!checkFlag)
                return i;
            if (entry->flag != 0)
                return i;
        }
    }
    return -1;
}
