#ifndef PIC_H
#define PIC_H

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char red;
    char green;
    char blue;
} color;

typedef struct {
    int width;
    int height;
    color** pixels;
} picture;

picture new_pic(int width, int height);
void save_pic(picture* pic, const char* filename);
void set_pixel(picture* pic, int x, int y, color c);




#endif // PIC_H