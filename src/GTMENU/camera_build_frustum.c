/* Recomputes a camera's screen scale and its view-volume edges from its window. */
void camera_set_frustum();
void camera_build_window_slopes();
void camera_build_frustum(int cam)
{
    camera_set_frustum(cam);
    camera_build_window_slopes(cam);
}
