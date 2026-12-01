struct SmokeParticleInitState {
    int f0;
    int f4;
    int f8;
    int pad[3];
    short f18;
    short f1a;
    short f1c;
    short f1e;
};
void crt_memset(void *, int, int);

void init_smoke_particle(struct SmokeParticleInitState *a0)
{
    int c0;
    int c1;
    crt_memset(a0, 0, 32);
    c0 = 0x7fc00080;
    c1 = 0x0026008f;
    a0->f8 = 0x0f8f0f80;
    a0->f18 = 16;
    a0->f1a = 17;
    a0->f1e = 4095;
    a0->f0 = c0;
    a0->f4 = c1;
    a0->f1c = 137;
}
