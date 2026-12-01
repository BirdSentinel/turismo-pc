/* Relocates one car-info table: points it at the packed table after its fixed-size rows and
   indexes that table in place. */
struct CarInfTable {
    char before_row_count_padding[14];
    unsigned short row_count;
    char *packed;
    int row_size;
    char rows[1];
};

void index_packed_table(char *);

void carinf_relocate_table(char *data)
{
    struct CarInfTable *table = (struct CarInfTable *)data;
    char *rows = table->rows;
    int size = table->row_count * table->row_size;
    char *packed = rows + size;

    table->packed = packed;
    index_packed_table(packed);
}
