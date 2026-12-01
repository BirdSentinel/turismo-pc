extern int current_course;
int course_info_by_index();
void set_car_model_bank();

void set_course_car_lighting(void)
{
    set_car_model_bank((unsigned int)*(unsigned char *)course_info_by_index(*(unsigned char *)&current_course) >> 7);
}
