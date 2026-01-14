#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "pic.h"


void draw_line(picture* pic, int x1, int y1, int x2, int y2, color c);
void sierpinski(picture* pic, double x, double y, double size, color c);
void sierpinski_div(picture* pic, double x, double y, double size, color c);
void sierpinski_carre(picture* pic, double x, double y, double size, color c);


#endif // TRIANGLE_H