#ifndef CHOICE_H
#define CHOICE_H

/* A prompt with two options. Opening it sets countdown, the frames the box
 * takes to slide in; it takes no input until countdown reaches zero. */
typedef struct Choice {
    char *title;
    char *options[2];
    signed char selected;
    signed char countdown;
} Choice;

void choice_open_first(Choice *choice);
void choice_open_second(Choice *choice);
int choice_input(Choice *choice, unsigned short *pad);

#endif
