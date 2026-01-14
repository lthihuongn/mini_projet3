#include <stdio.h>
#include <stdlib.h>
#include "pic.h"
#include "triangle.h"


int main(int argc, char const *argv[]){

    //1) test
    int width = 800;
    int height = 600;

    picture pic = new_pic(width, height);
    color red = {255, 0, 0};
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            set_pixel(&pic, x, y, red);
        }
    }
    save_pic(&pic, "test.ppm");

    //2) test draw_line
    picture pic2 = new_pic(10, 10);
    
    // Fond blanc
    color white = {255, 255, 255};
    for (int y = 0; y < 10; y++) {
        for (int x = 0; x < 10; x++) {
            set_pixel(&pic2, x, y, white);
        }
    }
    
    // Lignes colorées
    color red_line = {255, 0, 0};
    color blue_line = {0, 0, 255};
    color green = {0, 255, 0};
    color magenta = {255, 0, 255};
    
    draw_line(&pic2, 2, 2, 7, 7, red_line);      // Ligne rouge diagonale
    draw_line(&pic2, 2, 7, 7, 2, blue_line);     // Ligne bleue diagonale
    draw_line(&pic2, 1, 2, 1, 7, green);         // Ligne verte gauche
    draw_line(&pic2, 8, 2, 8, 7, green);         // Ligne verte droite
    draw_line(&pic2, 2, 1, 7, 1, magenta);       // Ligne magenta haut
    draw_line(&pic2, 2, 8, 7, 8, magenta);       // Ligne magenta bas
    
    save_pic(&pic2, "test_lines.ppm");

    //3) test sierpinski - triangle équilatéral 400x350
    picture pic3 = new_pic(400, 350);
    
    // Fond blanc
    for (int y = 0; y < 350; y++) {
        for (int x = 0; x < 400; x++) {
            set_pixel(&pic3, x, y, white);
        }
    }
    
    // Triangle noir de taille 400, sommet en (0, 349)
    color black = {0, 0, 0};
    sierpinski(&pic3, 0, 349, 400, black);
    save_pic(&pic3, "sierpinski.ppm");

    picture pic4 = new_pic(400, 350);
    
    // Fond blanc
    for (int y = 0; y < 350; y++) {
        for (int x = 0; x < 400; x++) {
            set_pixel(&pic4, x, y, white);
        }
    }
    
    // Test sierpinski_div avec taille 400
    sierpinski_div(&pic4, 0, 349, 400, black);
    save_pic(&pic4, "sierpinski_div.ppm");



    //4-5) Sierpinski avec carrés
    picture pic6 = new_pic(400, 350);
    
    // Fond blanc
    for (int y = 0; y < 350; y++) {
        for (int x = 0; x < 400; x++) {
            set_pixel(&pic6, x, y, white);
        }
    }
    
    color red2 = {255, 0, 0};
    sierpinski_carre(&pic6, 0, 349, 400, red2);
    
    save_pic(&pic6, "sierpinski_carre.ppm");
    printf("Image 'sierpinski_carre.ppm' created (avec carrés).\n");

    return 0;
}
