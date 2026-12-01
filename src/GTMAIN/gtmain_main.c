void gtmain_init(void);
void run_session(void);
void gtmain_exec_next(int);

void gtmain_init();
void gtmain_exec_next();
void run_session();

void gtmain_run_main(void)
{
    gtmain_init();
    run_session();
    gtmain_exec_next(0);
}
