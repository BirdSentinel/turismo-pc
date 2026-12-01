typedef struct { int a, b, c, d; } S16;

static S16 *copy_quad_words(S16 *a0, S16 *a1)
{
    int t0 = a1->a;
    int t1 = a1->b;
    a0->a = t0;
    t0 = a1->c;
    a0->b = t1;
    t1 = a1->d;
    a0->c = t0;
    a0->d = t1;
    return a0;
}
