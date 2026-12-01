/* Close a recorded input stream, writing its pending run. */
#include "input_stream.h"

void input_stream_finish(struct InputStream *stream)
{
    unsigned short ended;
    int repeat;

    if (stream != 0) {
        ended = stream->ended;
        stream->ended = 1;
        repeat = stream->repeat;
        if (ended == 0 && repeat >= 0) {
            input_stream_put_run(stream);
        }
    }
}
