/* Program entry and C startup: saves caller registers, switches to g_crt_stack_top if set,
   records section bounds, clears .bss, runs main, and returns via _crt_return. */

/* The linker supplies the bounds of .text, .data and .bss. */
extern char _ftext[], etext[], _fdata[], edata[];
extern char _fbss[], end[];

unsigned int g_boot_saved_sp = 0;
unsigned int g_boot_saved_ra = 0;
unsigned int g_boot_saved_regs[8] = { 0 };
static char *programTextStart = _ftext;
static int programTextSize = 0;
static char *programDataStart = _fdata;
static int programDataSize = 0;
static char *programBssStart = _fbss;
static int programBssSize = 0;

asm("	.text\n"
    "	.globl	_start\n"
    "_start:\n"
    "	la	$2, g_boot_saved_regs\n"
    "	sw	$16, 0($2)\n"
    "	sw	$17, 4($2)\n"
    "	sw	$18, 8($2)\n"
    "	sw	$19, 12($2)\n"
    "	sw	$20, 16($2)\n"
    "	sw	$21, 20($2)\n"
    "	sw	$22, 24($2)\n"
    "	sw	$23, 28($2)\n"
    "	lw	$2, g_crt_stack_top\n"
    "	sw	$29, g_boot_saved_sp\n"
    "	beq	$2, $0, 1f\n"
    "	move	$29, $2\n"
    "1:	sw	$31, g_boot_saved_ra\n"
    "	j	_crt_start\n"
    "\n"
    "	.globl	_crt_return\n"
    "_crt_return:\n"
    "	lw	$31, g_boot_saved_ra\n"
    "	lw	$29, g_boot_saved_sp\n"
    "	la	$2, g_boot_saved_regs\n"
    "	lw	$16, 0($2)\n"
    "	lw	$17, 4($2)\n"
    "	lw	$18, 8($2)\n"
    "	lw	$19, 12($2)\n"
    "	lw	$20, 16($2)\n"
    "	lw	$21, 20($2)\n"
    "	lw	$22, 24($2)\n"
    "	lw	$23, 28($2)\n"
    "	move	$2, $4\n"
    "	j	$31\n"
    "	.data\n");

extern void crt_runtime_init();
extern int main();
extern void crt_exit();

#if defined(VERSION_US) || defined(VERSION_EU)
int g_crt_main_argc = 0;
char **g_crt_main_argv = 0;
#else
int g_crt_main_argc;
char **g_crt_main_argv;
#endif

static void _crt_start(int argc, char **argv)
{
    long *p;

    programTextSize = etext - _ftext;
    programDataSize = edata - _fdata;
    programBssSize = end - _fbss;
    g_crt_main_argc = argc;
    g_crt_main_argv = argv;
    p = (long *)end;
    while (p >= (long *)_fbss) {
        *--p = 0;
    }
    crt_runtime_init();
    crt_exit(main(argc, argv));
}
