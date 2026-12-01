/* matrix_shift_left(dst, src, shift): negates shift and falls through into matrix_shift_right. */
__asm__(
    ".text\n"
    ".globl matrix_shift_left\n"
    ".ent matrix_shift_left\n"
    "matrix_shift_left:\n"
    "\tsub $6, $0, $6\n"
    ".end matrix_shift_left\n"
);
