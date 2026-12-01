/* Recomputes a camera's screen scale and its view-volume edges from its window. */
void camera_calc_projection();
void camera_calc_edges();
void camera_build_frustum(void *cam)
{
    camera_calc_projection(cam);
    camera_calc_edges(cam);
}
