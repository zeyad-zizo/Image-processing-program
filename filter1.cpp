#include <iostream>
#include <string>
#include "Image_Class.h"
#include <algorithm>

using namespace std;

// داله عكس الوان
void invert_image_filter(Image& img) {
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            img(i, j, 0) = 255 - img(i, j, 0);
            img(i, j, 1) = 255 - img(i, j, 1);
            img(i, j, 2) = 255 - img(i, j, 2);
        }
    }
}

//داله الدراك زون والوايت زون
void dark_lite_filter(Image& img , string check) {
    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            for (int k = 0; k < 3 ; k++) {
                if (check=="yes") {
                    int val = 1.5*  img(i, j, k);
                    img(i, j, k) =  min(255 , val);
                }
                else {
                    int val = 0.5 * img(i, j, k);
                    img(i, j, k) = img(i, j, k) - val;
                }
            }
        }
    }
}


int main() {
    string filter;
    cout << "Enter image path: " << endl;
    cin >> filter;

    Image img(filter);
    cout << "Enter Which filter do you want: " << endl;
    string name;
    cin >> name;
    if (name =="dark_lite_filter") {
        cout << "Do you need dark filter? " << endl;
        string check;
        cin >> check;
        if (check == "yes") {
            dark_lite_filter(img, "yes");
            invert_image_filter(img);
            string output = "images/output_dark.jpg";
            img.saveImage(output);
            cout << "Dark_filter applied and image saved as " << output << "!" << endl;
        }
        else {
            dark_lite_filter(img, "no");
            invert_image_filter(img);
            string output = "images/output_lite.jpg";
            img.saveImage(output);
            cout << "lite_filter applied and image saved as " << output << "!" << endl;
        }

    }
    else if (name == "invert_image_filter") {
        invert_image_filter(img);
        string output = "images/output_invert.jpg";
        img.saveImage(output);
        cout << "Filter applied and image saved as " << output << "!" << endl;

    }



    return 0;
}