/* Replay: clears a replay buffer and copies len bytes of a replay into it. */
int crt_memset();
int crt_memcpy();

void copy_replay_buffer(char *dst, char *src, int len)
{
    crt_memset(dst, 0, 0x2354);
    crt_memcpy(dst, src, len);
}
