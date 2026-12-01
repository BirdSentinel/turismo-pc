/* Replay data and directory staging in the memory-card buffer. */

void replay_dir_insert();
void replay_dir_delete();

void replay_dir_replace(int card_buf, int name, int size, int idx, int car_id, int course, int run_mode, int time, int exec_mode, int mode_detail)
{
    replay_dir_delete(card_buf, idx);
    replay_dir_insert(card_buf, size, name, idx, car_id, course, run_mode, time, exec_mode, mode_detail);
}
