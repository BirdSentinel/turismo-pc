/* End-of-stream query for replay playback. */
#include "input_stream.h"

int input_stream_ended(const struct InputStream *stream)
{
    return stream != 0 ? stream->ended : 1;
}
