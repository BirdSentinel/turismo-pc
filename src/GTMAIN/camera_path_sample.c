/* Sample a camera path in the format selected by its header. */

#include "camera_path.h"

void camera_sample_path(Vec3i *out, CameraPath *path)
{
    unsigned short type;

    type = path->type;
    switch (type) {
    case CAMERA_PATH_LINEAR:
        camera_path_linear((LinePath *)path, out);
        break;
    case CAMERA_PATH_SPLINE:
        camera_path_spline((SplinePath *)path, out);
        break;
    }
}
