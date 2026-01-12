#include "triangle.h"

void draw_line(picture* pic, int x1, int y1, int x2, int y2, color c) {
    // Calcul du nombre de pixels à tracer
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int n = (dx > dy ? dx : dy) + 1; //Si condition realisée n = dx sinon dy*
    /*int n = 0;
    if (dx >= dy) {
        n = dx + 1;
    } else {
        n = dy + 1;
    }*/


    
    // Tracer les n pixels
    for (int i = 0; i < n; i++) {
        int x = x1 + (x2 - x1) * i / (n - 1);
        int y = y1 + (y2 - y1) * i / (n - 1);
        set_pixel(pic, x, y, c);
    }
}
