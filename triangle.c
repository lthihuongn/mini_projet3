#include "triangle.h"
#include <stdlib.h>
#include <math.h>

void draw_line(picture* pic, int x1, int y1, int x2, int y2, color c) {
    // n pixels à tracer
    int dx = abs(x2 - x1); //abs = valeur absolue
    int dy = abs(y2 - y1);
    int n = (dx > dy ? dx : dy) + 1; // = n = max(|x1-x2|, |y1-y2|) + 1

    /*int n = 0;
    if (dx >= dy) {
        n = dx + 1;
    } else {
        n = dy + 1;
    }*/
    
    //tracer  n pixels
    for (int i = 0; i < n; i++) {
        int x = x1 + (x2 - x1) * i / (n - 1);
        int y = y1 + (y2 - y1) * i / (n - 1);
        set_pixel(pic, x, y, c);
    }
}

void sierpinski(picture* pic, double x, double y, double size, color c) {
    if (size < 2) {
        return;
    } else if (size < 4) {
        // petits triangles : tracer un point
        set_pixel(pic, (int)x, (int)y, c);
    } else {
        // tracer le triangle
        int x1 = (int)x;
        int y1 = (int)y;
        int x2 = (int)(x + size - 1);
        int y2 = (int)y;
        int x3 = (int)(x + size / 2);
        int y3 = (int)(y - size * sqrt(3) / 2);
        
        draw_line(pic, x1, y1, x2, y2, c);  // cote bas
        draw_line(pic, x1, y1, x3, y3, c);  // cote gauche
        draw_line(pic, x2, y2, x3, y3, c);  // cote droit
        
        //trace 3 triangles plus petits
        sierpinski(pic, x, y, size / 2, c);    // bas gauche
        sierpinski(pic, x + size / 2, y, size / 2, c);     // bas droite
        sierpinski(pic, x + size / 4, y - size * sqrt(3) / 4, size / 2, c); // haut
    }
}

void sierpinski_div(picture* pic, double x, double y, double size, color c) {
    if (size < 300) {
        sierpinski(pic, x, y, size, c);
    } else {
        // trace 3 triangles deux fois plus petit (size/2)
        // bas gauche
        sierpinski(pic, x, y, size / 2, c);
        
        // bas droite
        sierpinski(pic, x + size / 2, y, size / 2, c);
        
        // haut
        sierpinski(pic, x + size / 4, y - size * sqrt(3) / 4, size / 2, c);
    }
}


void sierpinski_carre(picture* pic, double x, double y, double size, color c) {
    if (size < 2) {
        return;
    }
    
    if (size >= 4) {
        // carre
        int x1 = (int)x;
        int y1 = (int)y;
        int x2 = (int)(x + size);
        int y2 = (int)(y - size);
        
        // trace 4 cotes 
        draw_line(pic, x1, y1, x2, y1, c);  // bas
        draw_line(pic, x1, y1, x1, y2, c);  // gauche
        draw_line(pic, x2, y1, x2, y2, c);  // droite
        draw_line(pic, x1, y2, x2, y2, c);  // haut
        
        sierpinski_carre(pic, x, y, size / 2, c);
        sierpinski_carre(pic, x + size / 2, y, size / 2, c);
        sierpinski_carre(pic, x + size / 4, y - size * sqrt(3) / 4, size / 2, c);
    }
}
