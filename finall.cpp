/*
section: 
Name: Zeyad Mohamed Abdelaziz Abdelaal | ID: 20250260 | made filters: 1,5,9,13
Name: Abdelrahman Ahmed Morsu Kamel    | ID: 20250350 | made filters: 2,6,10,14
Name: Youssef                          | ID: 20250769 | made filters: 3,7,11,15
Name: Abdelrahman                      | ID: 20251230 | made filters:4,8,12,16
 */

#include <iostream>
#include "Image_Class.h"
#include <filesystem>
#include <bits/stdc++.h>
using namespace std;
// Functions Prototype
Image simple_frame(Image& img);
Image fancy_frame(Image& img);
Image resize_image(Image& img);

void invert_image(Image &image);
void dark_light(Image &image);
void grayscale_luminance(Image &image);
void grayscale_average(Image &image);
void horizontal_flip(Image &image);
void vertical_flip(Image &image);
void black_and_white(Image &image);
void rotate_270(Image &image);
void rotate_90(Image &image);
void rotate_180(Image &image);
void rotate_freely(Image &image);
void rotate_filter(Image &image);
void image_information(Image &image, string file);
void filters_menu();

// Helper function to check if file extension is valid
bool is_valid_extension(const string &filename) {
    string ext = "";
    size_t dot_pos = filename.find_last_of('.');
    if (dot_pos != string::npos) {
        ext = filename.substr(dot_pos);
        for (char &c : ext) c = tolower(c); // Convert extension to lowercase
    }
    return (ext == ".jpg" || ext == ".bmp" || ext == ".png" || ext == ".tga");
}

// Function to handle loading an image
bool load_Image(Image*& image, string &currentFilename) {
    string filename;
    cout << "Enter the image name: ";
    cin >> filename;

    if (!filesystem::exists(filename) || !filesystem::is_regular_file(filename)) {
        cout << "Error: File '" << filename << "' does not exist!\n";
        return false;
    }
    if (!is_valid_extension(filename)) {
        cout << "Error: Invalid file extension! Supported: .jpg, .bmp, .png, .tga\n";
        return false;
    }

    try {
        if (image != nullptr) {
            delete image;
        }
        image = new Image(filename);
        currentFilename = filename;
        cout << "Image loaded successfully!\n";
        return true;
    } catch (...) {
        cout << "Error loading image file!\n";
        return false;
    }
}

// Function to handle saving an image
void save_image_work_flow(Image &image, string &currentFilename, bool &modified) {
    cout << "Do you want to save in the same file (" << currentFilename << ")? (y/n): ";
    char choice;
    cin >> choice;

    string saveFilename = currentFilename;
    if (choice == 'n' || choice == 'N') {
        cout << "Enter new filename (with extension .jpg, .bmp, .png, .tga): ";
        cin >> saveFilename;
        while (!is_valid_extension(saveFilename)) {
            cout << "Invalid extension! Please enter a filename ending with .jpg, .bmp, .png, or .tga: ";
            cin >> saveFilename;
        }
    }
    try {
        image.saveImage(saveFilename);
        currentFilename = saveFilename;
        modified = false;
        cout << "Image saved successfully as '" << saveFilename << "'!\n";
    } catch (...) {
        cout << "Error saving image!\n";
    }
}

// Prompt user to save if image was modified
void check_and_save_prompt(Image &image, string &currentFilename, bool &modified) {
    if (modified) {
        cout << "You have unsaved changes! Do you want to save before proceeding? (y/n): ";
        char choice;
        cin >> choice;
        if (choice == 'y' || choice == 'Y') {
            save_image_work_flow(image, currentFilename, modified);
        }
    }
}

int main() {
    Image* currentImage = nullptr;
    string currentFilename = "";
    bool modified = false;

    cout << "=========== Welcome to Image Editor ===========\n";

    // Step 1: Initial load
    while (!load_Image(currentImage, currentFilename)) {
        cout << "Please try loading a valid image file.\n";
    }

    // Main program menu loop
    while (true) {
        filters_menu();
        int option;
        cout << "Enter choice: ";
        if (!(cin >> option)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        switch (option) {
            case 0: { // Load a new image
                check_and_save_prompt(*currentImage, currentFilename, modified);
                if (loadImage(currentImage, currentFilename)) {
                    modified = false;
                }
                break;
            }
            case 1: { // Filter 1: Grayscale
                cout << "Select Grayscale Method:\n(1) Luminance\n(2) Average\nChoice: ";
                int sub;
                cin >> sub;
                if (sub == 1) grayscale_luminance(*currentImage);
                else grayscale_average(*currentImage);
                modified = true;
                cout << "Grayscale filter applied successfully!\n";
                break;
            }
            case 2: { // Filter 2: Black and White
                black_and_white(*currentImage);
                modified = true;
                cout << "Black and White filter applied successfully!\n";
                break;
            }
            case 3: { // Filter 3: Invert Image
                invert_image(*currentImage);
                modified = true;
                cout << "Invert filter applied successfully!\n";
                break;
            }
            case 4: { // Filter 4: Frame (Placeholder / Expansion)
                cout << "Filter 4 (Frame) is selected.\n";
                cout<<"pls enter :1 for simple frame\n"<< "pls enter :2 for fancy frame\n";
                int l; cin>>l;
                if(l==1)
                {
                    simpleframe(*currentImage);
                      cout << "Filter 4 (simpl Frame) applied successfully!\n";
                }
                else if(l==2)
                {
                    fancyframe(*currentImage;
                    cout << "Filter 4 (fancy Frame) applied successfully!\n";
                }
                modified = true;
                break;
            }
            case 5: { // Filter 5: Flip Image
                cout << "Select Flip direction:\n(1) Horizontal\n(2) Vertical\nChoice: ";
                int sub;
                cin >> sub;
                if (sub == 1) horizontal_flip(*currentImage);
                else vertical_flip(*currentImage);
                modified = true;
                cout << "Flip filter applied successfully!\n";
                break;
            }
            case 6: { // Filter 6: Rotate Image
                rotate_filter(*currentImage);
                modified = true;
                cout << "Rotate filter applied successfully!\n";
                break;
            }
            case 7: { // Filter 7: Darken and Lighten Image
                cout << "Do you want to lighten the image? (yes/no): ";
                dark_light(*currentImage);
                modified = true;
                cout << "Darken/Lighten filter applied successfully!\n";
                break;
            }
            case 8: { // Filter 8: Resizing Images (Placeholder / Expansion)
                cout << "Filter 8 (Resizing) is selected.\n";
                resize_image(*currentImage);
                modified = true;
                break;
            }
            case 9: { // Save Image
                save_image_work_flow(*currentImage, currentFilename, modified);
                break;
            }
            case 10: { // Exit
                check_and_save_prompt(*currentImage, currentFilename, modified);
                cout << "Exiting program. Goodbye!\n";
                if (currentImage != nullptr) delete currentImage;
                return 0;
            }
            default:
                cout << "Invalid option! Please select between 0 and 10.\n";
                break;
        }
    }

    return 0;
}

// ---------------- Filter Implementations ----------------
//***/ /***//***//***//***//***//
// AI-generated by [abdalrahman]
//filter 4
void simple_frame(Image& img) {
    Image image(img.width+40,img.height+40);
    cout<<"Enter the color of frame in RGB format (0-255 for each channel): ";
    int r, g, b;
    cin >> r >> g >> b;
    for(int i = 0; i < image.height; i++){

        for(int j = 0; j < image.width; j++){
            if(i > 20 && i < image.height-20 && j > 20 && j < image.width-20){
                for(int k = 0; k < 3; k++){
                image(j,i,k) = img(j-20,i-20,k);
            }
            }
            if( i < 20 || (i > image.height-20) || ( j < 20) || j > image.width-20){
                image(j,i,0) = r;
                image(j,i,1) = g;
                image(j,i,2) = b;
            }
        }
    }
    img = image;
}
//***/ /***//***//***//***//***//
// AI-generated by [abdalrahman]
//filter 4 p2
void fancy_frame(Image& img){
    cout<<"Enter the color of frame in RGB format (0-255 for each channel): ";
    int r, g, b;
    cin >> r >> g >> b;
    Image image(img.width+80,img.height+80);
    for(int i = 0; i < image.height; i++)
    {
        for(int j = 0; j < image.width; j++)
        {
        if(i >= 40 && i <= image.height-40 && j >= 40 && j <= image.width-40)
        {
            if(i < 70  && j >= 70 && j <= 80)
            {
              for(int k=0;k<3;k++)
            {
                image(j,i,k)=125;
            }
            }

            int e=(img.width+img.height)/2*10/100;
            if((i<=e && j<=e) || (i<=e && j>=image.width-e) || (i>=image.height-e && j<=e) || (i>=image.height-e && j>=image.width-e))//مربعات الاطراف
            {
              for(int k=0;k<3;k++)
            {
                if(k==0 or k==1)
                {
                    image(j,i,k)=0;
                }
                else
                {
                    image(j,i,k)=200;
                }
                image(j,i,k)=125;
            }
            }
            else
            {
            for(int k=0;k<3;k++)
            {
                image(j,i,k)=img(j-40,i-40,k);
            }
            }
        }
            if( i<30 || (i>image.height-30) || (j<30) || j>image.width-30)
            {
                image(j,i,0)=0;
                image(j,i,1)=0;
                image(j,i,2)=200;
            }
            if(( i>30 && i<40) || (i<image.height-30 && i>image.height-40) || (j>30 && j<40) || ( j<image.width-30 && j>image.width-40))
            {
                image(j,i,0) = 125;
                image(j,i,1) = 125;
                image(j,i,2) = 125;
            }
        }
    }
    img = image;
}
    //add another frame 
//***/ /***//***//***//***//***//
// AI-generated by [abdalrahman]
void resize_image(Image& img)
    {
    cout<<"Enter the new height and width of the image";
    int newh,neww;
    cin>>newh>>neww;
    float hp=img.height*1.0/newh;
    float wp=img.width*1.0/neww;
    Image img2(neww,newh);
    for(int i=0;i<newh;i++)
    {
        for(int j=0;j<neww;j++)
        {
            for(int k=0;k<3;k++)
            {
                img2(j,i,k)=img(j*wp,i*hp,k);
            }
        }
    }
    img =img2;
    }
void rotate_filter(Image &image) {
    cout << "Which degree do you want: /90/ /180/ /270/ \nor FREELY: ";
    string deg;
    cin >> deg;

    if (deg == "270") {
        rotate_270(image);
    } else if (deg == "90") {
        rotate_90(image);
    } else if (deg == "180") {
        rotate_180(image);
    } else if (deg == "FREELY" || deg == "freely") {
        rotate_freely(image);
    } else {
        cout << "Invalid choice!\n";
    }
}

void image_information(Image &image, string file) {
    cout << "File: " << file << '\n';
    cout << "Image height: " << image.height << " px" << '\n';
    cout << "Image width: " << image.width << " px" << '\n';
}

void filters_menu() {
    cout << "\n================ Filters Menu ================\n";
    cout << "(0) Load a new image\n";
    cout << "(1) Filter 1: Grayscale Conversion\n";
    cout << "(2) Filter 2: Black and White\n";
    cout << "(3) Filter 3: Invert Image\n";
    cout << "(4) Filter 4: Adding a Frame to the Picture\n";
    cout << "(5) Filter 5: Flip Image\n";
    cout << "(6) Filter 6: Rotate Image\n";
    cout << "(7) Filter 7: Darken and Lighten Image\n";
    cout << "(8) Filter 8: Resizing Images\n";
    cout << "(9) Save the image\n";
    cout << "(10) Exit\n";
    cout << "==============================================\n";
}

void dark_light(Image& image) {
    string option;
    cin >> option;
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            for (int k = 0; k < 3; k++) {
                if (option == "yes" || option == "Yes") {
                    int val = 1.5 * image(i, j, k);
                    image(i, j, k) = min(255, val);
                } else {
                    int val = 0.5 * image(i, j, k);
                    image(i, j, k) = image(i, j, k) - val;
                }
            }
        }
    }
}

void invert_image(Image& image) {
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            image(i, j, 0) = 255 - image(i, j, 0);
            image(i, j, 1) = 255 - image(i, j, 1);
            image(i, j, 2) = 255 - image(i, j, 2);
        }
    }
}

void black_and_white(Image &image) {
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            unsigned int avg = 0;
            for (int k = 0; k < 3; ++k) {
                avg += image(i, j, k);
            }

            avg /= 3;
            if (avg > 128) avg = 255;
            else avg = 0;

            for (int l = 0; l < 3; ++l) {
                image(i, j, l) = avg;
            }
        }
    }
}

void rotate_270(Image &image) {
    Image rotated(image.height, image.width);
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            int newx = j;
            int newy = image.height - 1 - i;
            for (int l = 0; l < 3; ++l) {
                rotated.setPixel(newx, newy, l, image.getPixel(i, j, l));
            }
        }
    }
    image = rotated;
}

void rotate_90(Image &image) {
    Image rotated(image.height, image.width);
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            int newx = image.width - 1 - j;
            int newy = i;

            for (int l = 0; l < 3; ++l) {
                rotated.setPixel(newx, newy, l, image.getPixel(i, j, l));
            }
        }
    }
    image = rotated;
}

void rotate_180(Image &image) {
    Image rotated(image.width, image.height);
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            for (int l = 0; l < 3; ++l) {
                int newX = image.width - 1 - i;
                int newY = image.height - 1 - j;
                rotated.setPixel(newX, newY, l, image.getPixel(i, j, l));
            }
        }
    }
    image = rotated;
}

void rotate_freely(Image &image) {
    constexpr double PI = 3.14159265358979323846;
    double theta;
    cout << "Enter the degree: ";
    cin >> theta;

    double rad = theta * (PI / 180.0);
    int dim = ceil(sqrt(image.width * image.width + image.height * image.height));

    double srcCenterX = image.width / 2.0;
    double srcCenterY = image.height / 2.0;
    double dstCenter = dim / 2.0;
    Image rotated(dim, dim);

    for (int dstY = 0; dstY < dim; dstY++) {
        for (int dstX = 0; dstX < dim; dstX++) {
            double x = dstX - dstCenter;
            double y = dstY - dstCenter;

            int srcX = round(x * cos(rad) - y * sin(rad) + srcCenterX);
            int srcY = round(x * sin(rad) + y * cos(rad) + srcCenterY);

            if (srcX >= 0 && srcX < image.width && srcY >= 0 && srcY < image.height) {
                rotated.setPixel(dstY, dstX, 0, image.getPixel(srcY, srcX, 0));
                rotated.setPixel(dstY, dstX, 1, image.getPixel(srcY, srcX, 1));
                rotated.setPixel(dstY, dstX, 2, image.getPixel(srcY, srcX, 2));
            } else {
                rotated.setPixel(dstY, dstX, 0, 0);
                rotated.setPixel(dstY, dstX, 1, 0);
                rotated.setPixel(dstY, dstX, 2, 0);
            }
        }
    }
    image = rotated;
}

void grayscale_luminance(Image &image) {
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            int gray = 0.2126 * image(i, j, 0) + 0.7152 * image(i, j, 1) + 0.0722 * image(i, j, 2);
            for (int x = 0; x < 3; x++) {
                image(i, j, x) = gray;
            }
        }
    }
}

void grayscale_average(Image &image) {
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            int gray = (image(i, j, 0) + image(i, j, 1) + image(i, j, 2)) / 3;
            for (int x = 0; x < 3; x++) {
                image(i, j, x) = gray;
            }
        }
    }
}

void horizontal_flip(Image &image) {
    Image new_image(image.width, image.height);
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            for (int x = 0; x < 3; x++) {
                new_image(i, j, x) = image(image.width - 1 - i, j, x);
            }
        }
    }
    image = new_image;
}

void vertical_flip(Image &image) {
    Image new_image(image.width, image.height);
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            for (int x = 0; x < 3; x++) {
                new_image(i, j, x) = image(i, image.height - 1 - j, x);
            }
        }
    }
    image = new_image;
}
