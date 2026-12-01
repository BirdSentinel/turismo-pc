/* Header of the loaded course.file data; course_set_pointers fills in its section pointers. */
#include "course_data.h"

extern int g_gtmain_track_nodes_ptr;
extern int g_gtmain_course_ai_lines_ptr;
void *course_fixup_header_lists();
int course_fixup_blocks();
void *course_fixup_models();
void course_bind_model_meshes();
void *course_fixup_meshes();
unsigned char *course_fixup_camera_events();

void course_set_pointers(CourseData *data)
{
    int models;
    void *meshes;
    void *camera_events;

    g_gtmain_course_data_ptr = data;
    data->nodes = course_fixup_header_lists(data);
    g_gtmain_track_nodes_ptr = (int)data->nodes;
    models = course_fixup_blocks(data->nodes);
    data->models = (struct ModelTable *)models;
    meshes = course_fixup_models(models);
    camera_events = course_fixup_meshes(meshes);
    data->camera_events = camera_events;
    course_bind_model_meshes(models, meshes);
    g_gtmain_course_ai_lines_ptr = (int)course_fixup_camera_events(camera_events);
}
