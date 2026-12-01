void heap_init();
void crt_init_hook_noop();
int crt_env_init();

void crt_runtime_init(void)
{
    heap_init();
    crt_env_init();
    crt_init_hook_noop();
}
