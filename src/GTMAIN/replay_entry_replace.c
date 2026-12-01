void mc_replay_entry_insert();
void mc_replay_entry_delete();
static void mc_replay_entry_replace(int card_buf, int name, int size, int idx, int car_id, int course, int run_mode, int time, int exec_mode, int mode_detail)
{
    mc_replay_entry_delete(card_buf, idx);
    mc_replay_entry_insert(card_buf, size, name, idx, car_id, course, run_mode, time, exec_mode, mode_detail);
}
asm("\t.globl\treplay_dir_replace\nreplay_dir_replace = mc_replay_entry_replace\n");
