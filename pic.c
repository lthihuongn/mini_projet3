#include "pic.h"

picture new_pic(int width, int height) {
    picture pic;
    pic.width = width;
    pic.height = height;
    pic.pixels = (color**)malloc(height * sizeof(color*));
    for (int i = 0; i < height; i++) {
        pic.pixels[i] = (color*)malloc(width * sizeof(color));
    }  
    return pic;

}

void save_pic(picture* pic, const char* filename) {
    FILE *f = fopen(filename, "wb"); //ouverture en mode binaire
        if (!f) {
            perror("Erreur ouverture fichier");
            return;
        }

        //en-tete PPM
        fprintf(f, "P6\n%d %d\n255\n", pic->width, pic->height);

        //pixels en binaire - ligne par ligne
        for (int i = 0; i < pic->height; i++) {
            fwrite(pic->pixels[i], sizeof(color), pic->width, f);
        }

        fclose(f);

}

void set_pixel(picture* pic, int x, int y, color c) {

    if (x >= 0 && x < pic->width && y >= 0 && y < pic->height) {
        pic->pixels[y][x] = c;
    }

}