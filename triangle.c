#include "triangle.h"
#include <stdlib.h>
#include <math.h>

void draw_line(picture* pic, int x1, int y1, int x2, int y2, color c) {
    // Calcul du nombre de pixels à tracer
    int dx = abs(x2 - x1); //abs = valeur absolue
    int dy = abs(y2 - y1);
    int n = (dx > dy ? dx : dy) + 1; // = n = max(|x1-x2|, |y1-y2|) + 1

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

void sierpinski(picture* pic, double x, double y, double size, color c) {
    // Condition d'arrêt : si taille < 2, trop petit pour tracer
    if (size < 2) {
        return;  // Ne rien tracer
    } else if (size < 4) {
        // Pour les très petits triangles, tracer juste un point
        set_pixel(pic, (int)x, (int)y, c);
    } else {
        // Tracer le triangle
        int x1 = (int)x;
        int y1 = (int)y;
        int x2 = (int)(x + size - 1);
        int y2 = (int)y;
        int x3 = (int)(x + size / 2);
        int y3 = (int)(y - size * sqrt(3) / 2);
        
        draw_line(pic, x1, y1, x2, y2, c);  // Côté bas
        draw_line(pic, x1, y1, x3, y3, c);  // Côté gauche
        draw_line(pic, x2, y2, x3, y3, c);  // Côté droit
        
        // Récursion : trace 3 triangles plus petits
        sierpinski(pic, x, y, size / 2, c);                                  // Bas gauche
        sierpinski(pic, x + size / 2, y, size / 2, c);                       // Bas droite
        sierpinski(pic, x + size / 4, y - size * sqrt(3) / 4, size / 2, c); // Haut
    }
}

void sierpinski_div(picture* pic, double x, double y, double size, color c) {
    // Condition d'arrêt : si taille < 300, trace un seul triangle
    if (size < 300) {
        sierpinski(pic, x, y, size, c);
    } else {
        // Sinon, trace 3 triangles, chacun deux fois plus petit (size/2)
        // Triangle en bas à gauche
        sierpinski(pic, x, y, size / 2, c);
        
        // Triangle en bas à droite
        sierpinski(pic, x + size / 2, y, size / 2, c);
        
        // Triangle du haut
        sierpinski(pic, x + size / 4, y - size * sqrt(3) / 4, size / 2, c);
    }
}


void sierpinski_carre(picture* pic, double x, double y, double size, color c) {
    if (size < 2) {
        return;
    }
    
    if (size >= 4) {
        // Tracer un carré au lieu d'un triangle
        int x1 = (int)x;
        int y1 = (int)y;
        int x2 = (int)(x + size);
        int y2 = (int)(y - size);
        
        // Les 4 côtés du carré
        draw_line(pic, x1, y1, x2, y1, c);  // Bas
        draw_line(pic, x1, y1, x1, y2, c);  // Gauche
        draw_line(pic, x2, y1, x2, y2, c);  // Droite
        draw_line(pic, x1, y2, x2, y2, c);  // Haut
        
        // Récursion : 3 carrés plus petits (même disposition que les triangles)
        sierpinski_carre(pic, x, y, size / 2, c);
        sierpinski_carre(pic, x + size / 2, y, size / 2, c);
        sierpinski_carre(pic, x + size / 4, y - size * sqrt(3) / 4, size / 2, c);
    }
}
