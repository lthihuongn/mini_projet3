#include <stdio.h>
#include <stdlib.h>
#include "pic.h"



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

    printf("Image 'test.ppm' created .\n");


    return 0;
}
