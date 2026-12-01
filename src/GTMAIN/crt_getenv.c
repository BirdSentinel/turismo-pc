int crt_strlen();
int crt_env_find();

int crt_getenv(int name)
{
    int v1;
    int v2;
    int v3;

    v1 = crt_strlen(name);
    v2 = crt_env_find(name, v1);
    if (v2 != 0) {
        v3 = v2 + v1 + 1;
    } else {
        v3 = 0;
    }
    return v3;
}
