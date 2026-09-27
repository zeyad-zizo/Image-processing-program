#include <iostream>
using namespace std;
#include "Image_Class.h"
#include <bits/stdc++.h>
int main() {
    string filename;
    cout << "Pls enter colored image name : ";
    cin >> filename;

    Image image(filename);
    cout<<"\n pls choose the filter: \n";
    cout<<"Filter1 /Black and white/: \n" ;
    cout<<"Filter2 /Rotate it/: \n" ;//user should use the degree
    string s;
    cin>>s;//Filter1 Filter2
    if (s=="Filter1") {
        for (int i = 0; i < image.width; ++i) {
            for (int j = 0; j < image.height; ++j) {
                unsigned  int avg = 0; // Initialize average value

                for (int k = 0; k < 3; ++k) {
                    avg += image(i, j, k); // Accumulate pixel values
                }

                avg /= 3; // Calculate average
                if (avg>128) avg=255;
                else avg=0;

                // Set all channels to the average value
                image(i, j, 0) = avg;
                image(i, j, 1) = avg;
                image(i, j, 2) = avg;
            }
        }
    }
    else if (s=="Filter2") {
        cout<<"Which degree do you want: /90/ /180/ /270/ \nor FREELY: ";
        string deg;
        cin>>deg;
        if (deg=="270") {
           // vector<vector<Image>>rotatedimage(image.width,vector<Image>(image.height));
            Image rotated(image.height, image.width);
            for (int i = 0; i < image.width; ++i) {
                for (int j = 0; j < image.height; ++j) {
                    int newx=j;
                    int newy=image.height-1-i;
                    rotated.setPixel(newx, newy, 0, image.getPixel(i, j, 0));
                    rotated.setPixel(newx, newy, 1, image.getPixel(i, j, 1));
                    rotated.setPixel(newx, newy, 2, image.getPixel(i, j, 2));
                }
            }
            image=rotated;
        }
        else if (deg=="90") {
            Image rotated(image.height, image.width);
            for (int i = 0; i < image.width; ++i) {
                for (int j = 0; j < image.height; ++j) {
                    int newx=image.width-1-j;
                    int newy=i;
                    rotated.setPixel(newx, newy, 0, image.getPixel(i, j, 0));
                    rotated.setPixel(newx, newy, 1, image.getPixel(i, j, 1));
                    rotated.setPixel(newx, newy, 2, image.getPixel(i, j, 2));
                }
            }
            image=rotated;
        }
        else if (deg == "180") {
            Image rotated(image.width, image.height);

            for (int x = 0; x < image.width; ++x) {
                for (int y = 0; y < image.height; ++y) {
                    for (int c = 0; c < 3; ++c) {
                        int newX = image.width - 1 - x;
                        int newY = image.height - 1 - y;
                        rotated.setPixel(newX, newY, c, image.getPixel(x, y, c));
                    }
                }
            }
            image = rotated;
        }
        else if (deg=="FREELY") {
            constexpr double PI = 3.14159265358979323846;
            double alpha;
            cout<<"Enter the degree: ";
            cin>>alpha;

            double rad = alpha * (PI / 180.0);
            int dim = ceil(sqrt(image.width * image.width + image.height * image.height));

            //Image centers
            double srcCenterX =image.width / 2.0;
            double srcCenterY = image.height / 2.0;
            double dstCenter = dim / 2.0;
            Image rotated(dim,dim);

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
                        rotated.setPixel(dstY,dstX,0 ,image.getPixel(srcY,srcX,0));
                        rotated.setPixel(dstY,dstX,1 ,image.getPixel(srcY,srcX,1));
                        rotated.setPixel(dstY,dstX,2 ,image.getPixel(srcY,srcX,2));
                    } else {
                        // Background color for pixels outside original frame
                        rotated.setPixel(dstY,dstX,0 ,0);
                        rotated.setPixel(dstY,dstX,1 ,0);
                        rotated.setPixel(dstY,dstX,2 ,0);
                    }
                }
            }
            image = rotated;
        }

    }

    cout << "Pls enter image name to store new image\n";
    cout << "and specify extension .jpg, .bmp, .png, .tga: ";

    cin >> filename;
    image.saveImage(filename);

    return 0;
}
