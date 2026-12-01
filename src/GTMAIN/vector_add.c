/* out = a + b for three-component int vectors; returns out. */
int *vector_add(int *out, int *a, int *b)
{
    int ax;
    int ay;
    int az;
    int bx;
    int by;
    int bz;

    ax = a[0];
    ay = a[1];
    az = a[2];
    bx = b[0];
    by = b[1];
    bz = b[2];
    out[0] = ax + bx;
    out[1] = ay + by;
    out[2] = az + bz;
    return out;
}
