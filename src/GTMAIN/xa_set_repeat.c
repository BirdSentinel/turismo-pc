/* XA streaming: whether the stream restarts (nonzero) or stops when it reaches its end. */
extern short xa_repeat;

void xa_set_repeat(int repeat)
{
    xa_repeat = repeat;
}
