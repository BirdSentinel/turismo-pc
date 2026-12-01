#if defined(VERSION_US) || defined(VERSION_EU)
struct Seq {
    struct Seq *next;
    unsigned short vol;
    unsigned short cur_vol;
};
extern struct {
    struct Seq *head;
    unsigned short rate;
    unsigned short vol;
} g_gtmenu_seq_engine_state;

void gtmenu_seq_update_volume_gtmenu(struct Seq *s);

void gtmenu_seq_set_master_vol(unsigned short vol)
{
    struct Seq *seq;

    g_gtmenu_seq_engine_state.vol = vol;
    for (seq = g_gtmenu_seq_engine_state.head; seq != 0; seq = seq->next) {
        gtmenu_seq_update_volume_gtmenu(seq);
    }
}
#endif
