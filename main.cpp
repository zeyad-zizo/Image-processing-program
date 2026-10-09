#include <iostream>
#include <bits/stdc++.h>
#include "Image_Class.h"
#include <algorithm>

void grayscale_luminance();
void grayscale_average();
void horizontal_flip();
void vertical_flip();
void resize_for_merge(Image &img, int newh, int neww);
void sunlight();

using namespace std;

int main() {

    sunlight();
    return 0;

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
void merge_with_resize() {
    Image img1("toy1.jpg");
    Image img2("toy2.jpg");
    int max_h = max(img1.height,img2.height);
    int max_w = max(img1.width,img2.width);
    Image merged_img(max_w, max_h);
    if (img1.height != max_h || img1.width != max_w) {

        resize_for_merge(img1, max_h, max_w);

    }
    else if (img2.height != max_h || img2.width != max_w) {
        resize_for_merge(img2, max_h, max_w);
    }
    for (int i = 0; i < max_w; i++) {
        for (int j = 0; j < max_h; j++) {
            for (int k = 0; k < 3; k++) {
                merged_img(i, j, k) = (img1(i , j, k) + img2(i , j, k)) / 2;
            }
        }
    }
    merged_img.saveImage("output1.jpg");
}
void merge_with_crop() {
    Image img1("toy1.jpg");
    Image img2("toy2.jpg");
    int min_h = min(img1.height,img2.height);
    int min_w = min(img1.width,img2.width);
    Image merged_img(min_w, min_h);
     for (int i = 0; i < min_w; i++) {
        for (int j = 0; j < min_h; j++) {
            for (int k = 0; k < 3; k++) {
                merged_img(i, j, k) = (img1(i , j, k) + img2(i , j, k)) / 2;
            }
        }
    }
    merged_img.saveImage("output2.jpg");

}
void resize_for_merge(Image &img, int newh, int neww)
{

    float hp=img.height*1.0/newh;
    float wp=img.width*1.0/neww;
    Image new_img(neww,newh);
    for(int i=0;i<newh;i++)
    {
        for(int j=0;j<neww;j++)
        {
            for(int k=0;k<3;k++)
            {
                new_img(j,i,k)=img((int)(j*wp),(int)(i*hp),k);
            }
        }
    }
    img = new_img;
}
void sunlight() {
    Image img("old_tv_image.jpg");
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            img(i, j, 0) = min(255, (int)(img(i, j, 0) * 1.25));
            img(i, j, 1) = min(255, (int)(img(i, j, 1) * 1.05));
            img(i, j, 2) = min(255, (int)(img(i, j, 2) * 0.85));
        }
    }
    img.saveImage("output3.jpg");
    cout << "OK" << "\n";
}
