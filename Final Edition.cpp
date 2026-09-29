#include <iostream>
using namespace std;
#include "Image_Class.h"
#include <bits/stdc++.h>


void grayscale_luminance();
void grayscale_average();
void horizontal_flip();
void vertical_flip();

// Filter 1: Black and White thresholding
void BlackAndWhiteFilter(Image &image);

// Rotation by 270 degrees
void rotate270(Image &image);

// Rotation by 90 degrees
void rotate90(Image &image);

// Rotation by 180 degrees
void rotate180(Image &image);


// Free degree rotation
void rotateFreely(Image &image);

// Filter 2 dispatcher: handles degree selection and invokes corresponding rotation function
void RotateFilter(Image &image) {
    cout << "Which degree do you want: /90/ /180/ /270/ \nor FREELY: ";
    string deg;
    cin >> deg;

    if (deg == "270") {
        rotate270(image);
    } else if (deg == "90") {
        rotate90(image);
    } else if (deg == "180") {
        rotate180(image);
    } else if (deg == "FREELY") {
        rotateFreely(image);
    }
}

int main() {
    cout << "Pls enter colored image name : ";
    string filename;
    cin >> filename;
    Image image(filename);

    cout << "\n pls choose the filter: \n";
    cout << "Filter1 /Black and white/: \n";
    cout << "Filter2 /Rotate it/: \n"; // user should use the degree
    string s;
    cin >> s; // Filter1 Filter2

    if (s == "Filter1") {
        BlackAndWhiteFilter(image);
    } else if (s == "Filter2") {
        RotateFilter(image);
    }

    cout << "Pls enter image name to store new image\n";
    cout << "and specify extension .jpg, .bmp, .png, .tga: ";

    cin >> filename;
    image.saveImage(filename);

    return 0;
}
void BlackAndWhiteFilter(Image &image) {
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            unsigned int avg = 0; // Initialize average value
            for (int k = 0; k < 3; ++k) {
                avg += image(i, j, k); // Accumulate pixel values
            }

            avg /= 3; // Calculate average
            if (avg > 128) avg = 255;
            else avg = 0;

            // Set all channels to the average value
            for (int l = 0; l < 3; ++l) {
                image(i, j, l) = avg;
            }
        }
    }
}

void rotate270(Image &image) {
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

void rotate90(Image &image) {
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

void rotate180(Image &image) {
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

void rotateFreely(Image &image) {
    constexpr double PI = 3.14159265358979323846;
    double alpha;
    cout << "Enter the degree: ";
    cin >> alpha;

    double rad = alpha * (PI / 180.0);
    int dim = ceil(sqrt(image.width * image.width + image.height * image.height));

    // Image centers
    double srcCenterX = image.width / 2.0;
    double srcCenterY = image.height / 2.0;
    double dstCenter = dim / 2.0;
    Image rotated(dim, dim);

    // Inverse Mapping Loop: Iterate over DESTINATION canvas pixels
    for (int dstY = 0; dstY < dim; dstY++) {
        for (int dstX = 0; dstX < dim; dstX++) {
            // Shift destination point to center origin
            double x = dstX - dstCenter;
            double y = dstY - dstCenter;

            // Apply inverse rotation matrix to find corresponding source point
            int srcX = round(x * cos(rad) - y * sin(rad) + srcCenterX);
            int srcY = round(x * sin(rad) + y * cos(rad) + srcCenterY);

            // Check if source point lies within original image bounds
            if (srcX >= 0 && srcX < image.width && srcY >= 0 && srcY < image.height) {
                rotated.setPixel(dstY, dstX, 0, image.getPixel(srcY, srcX, 0));
                rotated.setPixel(dstY, dstX, 1, image.getPixel(srcY, srcX, 1));
                rotated.setPixel(dstY, dstX, 2, image.getPixel(srcY, srcX, 2));
            } else {
                // Background color for pixels outside original frame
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
        for (int j = 0; j < image.height ; j++) {
            int gray = 0.2126 * image(i, j, 0) + 0.7152 * image(i, j, 1) + 0.0722 * image(i, j, 2);
            for (int x = 0; x < 3; x++) {
                image(i, j, x) = gray;
            }
        }
    }
    image.saveImage("output.jpg");
}

void grayscale_average(Image &image) {
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height ; j++) {
            int gray = (image(i, j, 0) + image(i, j, 1) + image(i, j, 2)) / 3;
            for (int x = 0; x < 3; x++) {
                image(i, j, x) = gray;
            }
        }
    }
    image.saveImage("output.jpg");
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
    new_image.saveImage("H_flipped.jpg");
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
    new_image.saveImage("V_flipped.jpg");
}
