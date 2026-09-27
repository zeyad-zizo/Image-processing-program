#include <iostream>
#include "Image_Class.h"

void add_frame();
void test();
void grayscale_luminance();
void grayscale_average();
void horizontal_flip();
void vertical_flip();

int main() {

    horizontal_flip();
    vertical_flip();
    grayscale_luminance();

    return 0;

}
void add_frame() {
    Image img("mario.bmp");

    for (int i = 0; i < img.width; i++) {
        for (int j = 0;  j < img. height; j++) {
            if ( (i >= 0 && i < 10) || i > img.width - 10){
                img(i, j, 0) = 0;
                img(i, j, 1) = 0;
                img(i, j, 2) = 255;
            }
            else if ((j >= 0 && j < 10) || j >= img.height - 10) {
                img(i, j, 0) = 0;
                img(i, j, 1) = 0;
                img(i, j, 2) = 255;
            }
        }
        img.saveImage("mar.jpg");
    }
}
void test() {
    Image img(200, 200);
    for (int i = 0; i < img.height; i++) {
        for (int j = 0; j < img.width ; j++) {
            for (int k = 0; k < img.channels; k++) {
                    img(i, j, k) = 150;
                }
            }
        }
    img.saveImage("output.jpg");
}

void grayscale_luminance() {
    Image img("night3.jpg");
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height ; j++) {
            int gray = 0.2126 * img(i, j, 0) + 0.7152 * img(i, j, 1) + 0.0722 * img(i, j, 2);
            for (int x = 0; x < 3; x++) {
                img(i, j, x) = gray;
            }
        }
    }
    img.saveImage("output.jpg");
}
void grayscale_average() {
    Image img("night3.jpg");
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height ; j++) {
            int gray = (img(i, j, 0) + img(i, j, 1) + img(i, j, 2)) / 3;
            for (int x = 0; x < 3; x++) {
                img(i, j, x) = gray;
            }
        }
    }
    img.saveImage("output.jpg");
}
void horizontal_flip() {
    Image img("night3.jpg");
    Image new_img(img.width, img.height);
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            for (int x = 0; x < 3; x++) {
                new_img(i, j, x) = img(img.width - 1 - i, j, x);
            }
        }
    }
    new_img.saveImage("H_flipped.jpg");
}
void vertical_flip() {
    Image img("night3.jpg");
    Image new_img(img.width, img.height);
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            for (int x = 0; x < 3; x++) {
                new_img(i, j, x) = img(i, img.height - 1 - j, x);
            }
        }
    }
    new_img.saveImage("V_flipped.jpg");
}