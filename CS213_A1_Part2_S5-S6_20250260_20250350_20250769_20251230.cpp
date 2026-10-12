/*
section: S5, S6
Name: Zeyad Mohamed Abdelaziz Abdelaal | ID: 20250260 | made filters: 1,5,9,13  (contributed to the menu)
Name: Abdelrahman Ahmed Morsy Kamel    | ID: 20250350 | made filters: 2,6,10,14 (contributed to the menu)
Name: Youssef Sameh Abdelsamad tawfiq  | ID: 20250769 | made filters: 3,7,11,15 (contributed to the menu)
Name: Abdelrahman Adel Abdeletawab Ali | ID: 20251230 | made filters: 4,8,12,16 (contributed to the menu)

Doc Link: https://docs.google.com/document/d/11ZKQoJ-LW8cOws5pU-MXWcy1TQy3zHVS/edit?usp=drivesdk&ouid=115546472637914702850&rtpof=true&sd=true
Video Link: https://drive.google.com/file/d/1qIZ6VnTXLdI-5rjDKNl4C5I26UHWJdV0/view?usp=drivesdk
 */
#include <iostream>
#include "Image_Class.h"
#include <filesystem>
#include <bits/stdc++.h>
using namespace std;
// Zeyad's functions
void grayscale_luminance(Image &image);
void grayscale_average(Image &image);
void horizontal_flip(Image &image);
void vertical_flip(Image &image);
void resize_for_merge(Image &img, int newh, int neww);
void merge_with_resize(Image &image1, Image &image2);
void merge_with_crop(Image &image1, Image &image2) ;
void sunlight(Image &image);

// p1 Functions Prototype by abdo
bool choiceframe(Image& img);
void simpleframe(Image& img); //filter 4
void fancyframe(Image& img);  //filter 4
void resize_image(Image& img); //filter 8
void infrared(Image& img);    //filter 16
void blur_image(Image& img);   //filter 12
//part 2 by refaai
void detect_imageedges(Image &image);
void  old_tv(Image &image);
//fliters youef start filters => inert image (3) , dark_light (7) , crop_image (11)
void crop_image(Image &image);
void invert_image(Image &image);
void dark_light(Image &image ,char &val);
void purple_filter(Image &image);
void black_and_white(Image &image);
void rotate_270(Image &image);
void rotate_90(Image &image);
void rotate_180(Image &image);
void rotate_filter(Image &image,bool &applied);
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
bool load_Image(Image *&image, string &currentFilename) {
    string filename;
    cout<<"Please, enter image name: ";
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
    string choice;
    cout << "Do you want to save in the same file (" << currentFilename << ")? (y/n): ";
    cin >> choice;

    // 1. Validate choice input
    while (choice != "y" && choice != "n") {
            cout << "Invalid choice! Please enter 'y' for yes or 'n' for no: ";
            getline(cin, choice);
    }
    string saveFilename = currentFilename;
    // 2. Handle new filename prompt
    if (choice == "n") {
        cout << "Enter new filename (with extension .jpg, .bmp, .png, .tga): ";
        cin >> saveFilename;

        while (!is_valid_extension(saveFilename)) {
            cout << "Invalid extension! Please enter a filename ending with .jpg, .bmp, .png, or .tga: ";
            cin >> saveFilename;
        }
    }
    // 3. Attempt image saving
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
        while (tolower(choice) != 'y' && tolower(choice) != 'n') {
            cout << "Invalid choice! Please enter 'y' for yes or 'n' for no: ";
            cin >> choice;
        }
        if (choice == 'y' || choice == 'Y') {
            save_image_work_flow(image, currentFilename, modified);
        }
    }
}

void filters_menu() {
    cout << "\n================ Filters Menu ================\n";
    cout << "(0)  Load a new image\n";
    cout << "(1)  Filter 1:  Grayscale Conversion\n";
    cout << "(2)  Filter 2:  Black and White\n";
    cout << "(3)  Filter 3:  Invert Image\n";
    cout << "(4)  Filter 4:  Adding a Frame to the Picture\n";
    cout << "(5)  Filter 5:  Flip Image\n";
    cout << "(6)  Filter 6:  Rotate Image\n";
    cout << "(7)  Filter 7:  Darken and Lighten Image\n";
    cout << "(8)  Filter 8:  Resizing Images\n";
    cout << "(9)  Filter 9:  Merge Filter\n";
    cout << "(10) Filter 10: Detect Image Edges\n";
    cout << "(11) Filter 11: Crop Image\n";
    cout << "(12) Filter 12: Purple Filter (Wano Night)\n";
    cout << "(13) Filter 13: Sunlight Filter\n";
    cout<<  "(14) Filter 14: Old Den Den Mushi (televisions)\n";
    cout<<  "(15) Filter 15: Blur Image\n";
    cout<<  "(16) Filter 16: Infrared Image\n";
    cout << "(17) Save the image\n";
    cout << "(18) Exit\n";
    cout << "==============================================\n";
}
int main() {
    Image* currentImage = nullptr;
    string currentFilename = "";
    bool modified = false;
    bool applied =true;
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
                if (load_Image(currentImage, currentFilename)) {
                    modified = false;
                }
                break;
                    }
            case 1: { // Filter 1: Grayscale
                cout << "Select Grayscale Method:\n(1) Luminance\n(2) Average\nChoice: ";
                int sub;
                cin >> sub;
                while (cin.fail() || sub != 1 && sub != 2) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid choice! Please enter 1 or 2\n";
                    cin >> sub;
                }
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
                cout<<"Select Frame Type: \n(1) Simple Frame \n(2) Fancy Frame\nChoice: ";
                modified = choiceframe(*currentImage);
                break;
            }
            case 5: { // Filter 5: Flip Image
                cout << "Select Flip direction:\n(1) Horizontal\n(2) Vertical\nChoice: ";
                int sub;
                cin >> sub;
                while (cin.fail() || sub != 1 && sub != 2) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid choice! Please enter 1 or 2\n";
                    cin >> sub;
                }
                if (sub == 1) horizontal_flip(*currentImage);
                else vertical_flip(*currentImage);
                modified = true;
                cout << "Flip Image filter applied successfully!\n";
                break;
            }
            case 6: { // Filter 6: Rotate Image
                rotate_filter(*currentImage,applied);
                modified = true;
                    if (applied)
                cout << "Rotate Image filter applied successfully!\n";
                break;
            }
            case 7: {
                // Filter 7: Darken and Lighten Image
                cout << "Select lightness mode: \n(d) Dark \n(l) Light\nchoice: ";
                char val;
                cin >> val;
                while (cin.fail() || val != 'd' && val != 'l') {
                    cout << "invalid input! Please enter d or l\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cin >> val;
                }
                if (val=='d') {
                    dark_light(*currentImage,val);
                    cout << "Dark Light filter applied successfully!\n";
                }
                else if (val=='l') {
                    dark_light(*currentImage,val);
                    cout << "Light filter applied successfully!\n";
                }
                modified = true;
                break;
            }
            case 8: { // Filter 8: Resizing Images (Placeholder / Expansion)
                resize_image(*currentImage);
                modified = true;
                cout << "Resize Image filter applied successfully!\n";
                break;
            }
            case 9: {// Filter 9: Merge Filter
                Image* second_image = nullptr;
                string sec_img;
                while (true) {
                    try {
                        cout << "Enter second image name: ";
                        cin >> sec_img;
                        second_image = new Image(sec_img);
                        cout << "Second image loaded successfully!\n";
                        break;
                    }
                    catch (const invalid_argument& e) {
                        cout << "Error: " << e.what() << "\nPlease try again.\n\n";
                    }
                }
                cout << "Select merge method: \n(1) Merge with resize\n (2) Merge with crop\n choice: ";
                int sub;
                cin >> sub;
                while (cin.fail() || sub != 1 && sub != 2) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid choice! Please enter 1 or 2\n";
                    cin >> sub;
                }
                if (sub == 1) {
                    merge_with_resize(*currentImage, *second_image);
                }
                else {
                    merge_with_crop(*currentImage, *second_image);
                }
                modified = true;
                cout << "Merge filter applied successfully!\n";
                break;
            }
            case 10: {// Filter 10: Detect Image Edge
                detect_imageedges(*currentImage);
                cout<<"Detect Image Edges filter applied successfully!\n";
                modified = true;
                break;
            }
            case 11: { // Filter 11: Crop Image
                crop_image(*currentImage);
                modified = true ;
                cout << "Crop Image filter applied successfully!\n";
                break;
            }
            case 12: // Filter 12: Purple Filter
            {
                purple_filter(*currentImage);
                modified = true;
                cout << "purple filter applied successfully!\n";
                break;
            }
            case 13: { // Filter 13: Sunlight Filter
                sunlight(*currentImage);
                modified = true;
                cout << "Sunlight Filter appliedd successfully!\n";
                break;
            }
            case 14: { // Filter 14: Old Den Den Mushi (televisions)
                old_tv(*currentImage);
                cout<<"Old Den Den Mushi (televisions) filter applied successfully!\n";
                modified = true;
                break;
            }

            case 15: { // Filter 15: Blur Filter
                blur_image(*currentImage);
                blur_image(*currentImage);
                blur_image(*currentImage);
                blur_image(*currentImage);
                blur_image(*currentImage);
                blur_image(*currentImage);
                cout<<"Blur filter applied successfully!\n";
                modified =true;
                break;
            }
            case 16:
            {
                infrared(*currentImage);
                cout<<"Infrared filter applied successfully!\n";
                modified = true;
                break;
            }
            case 17: { // Save Image
                save_image_work_flow(*currentImage, currentFilename, modified);
                break;
            }
            case 18: { // Exit
                check_and_save_prompt(*currentImage, currentFilename, modified);
                cout << "Exiting program. Goodbye!\n";
                if (currentImage != nullptr) delete currentImage;
                return 0;
            }
            default:
                cout << "Invalid option! Please select between 0 and 18.\n";
                break;
        }
    }

    return 0;
}
bool choiceframe(Image& img)
{
    int l;  cin>>l;
    if(l==1)
    {
        simpleframe(img);
        return true;
    }
    else if(l==2)
    {
        fancyframe(img);
        return true;
    }
    else{
        cout<<"please, enter the correct choice 1 or 2 only";
        return choiceframe(img);
    }
}
// ---------------- Filter Implementations ----------------
void simpleframe(Image& img) //filter 4
{
    Image image(img.width+40,img.height+40);
    cout<<"Enter the color of frame in RGB format (0-255 for each channel): ";
    int r, g, b;
    cin >> r >> g >> b;
    for(int i=0;i<image.height;i++)
    {
        for(int j=0;j<image.width;j++)
        {
            if(i>20 && i<image.height-20 && j>20 && j<image.width-20)
            {
                for(int k=0;k<3;k++)
            {
                image(j,i,k)=img(j-20,i-20,k);
            }
            }
            if( i<20 || (i>image.height-20) || (j<20) || j>image.width-20)
            {
                image(j,i,0)=r;
                image(j,i,1)=g;
                image(j,i,2)=b;
            }
        }
    }
    img=image;
}

void  fancyframe(Image& img)//filter 4 p2
{
    cout<<"Enter the color of the outer frame in RGB format (0-255):\n";
    int r1, g1, b1;
    cin >> r1 >> g1 >> b1;
    cout<<"Enter the color of the inner frame in RGB format (0-255):\n";
    int r2, g2, b2;
    cin >> r2 >> g2 >> b2;
    int a=img.width;
    int b=img.height;
    int u=((a+b)/2)*1/5;
    Image image(img.width +u, img.height +u);
    for (int i = 0; i < image.height; i++)
    {
        for (int j = 0; j < image.width; j++)
        {

            if ((i <3*u/8) || (i > image.height - 3*u/8) || (j < 3*u/8) || j > image.width - 3*u/8) //اضافه الاطار الاول علي الصوره النسخه
            {
                image(j, i, 0) = r1;
                image(j, i, 1) = g1;
                image(j, i, 2) = b1; ;
            }
            if ((i >= ceil(3*u/8) && i <= u/2) || (i <= image.height - 3*u/8 && i >= image.height - u/2) || (j >= ceil(3*u/8) && j <= u/2) || (j <= image.width - 3*u/8 && j >= image.width - u/2)) //  علي الصوره النسخه اضافه الااطر الثاني
            {
                image(j, i, 0) = r2;
                image(j, i, 1) = g2;
                image(j, i, 2) = b2;
            }
            else if(i> ceil(u/2) && i<image.height-u/2 && j>ceil(u/2) && j<image.width-u/2)// الصوره الاصليه
            {
                for(int k=0;k<3;k++)
                {
                image(j,i,k)=img(j-u/2,i-u/2,k);
                }
                if(((i<u/2+u/2) || (i>image.height-u/2-u/2)) && ( j<u/2+u/2 || j>image.width-u/2-u/2))//المكعبات في اطراف الصوره الاصليه
                {
                    image(j,i,0)=r2;
                    image(j,i,1)=g2;
                    image(j,i,2)=b2;
                }
            }
        }
    }
    img =image;
}
//blur box image
void blur_image(Image& img){
    Image img2(img.width,img.height);
    for(int i=1; i<img.height-1;i++)
    {
        for(int j=1; j<img.width-1;j++)
        {
            for(int k=0;k<3;k++)
            {
                img2(j,i,k)=((img(j,i,k))+img(j+1,i,k)+img(j+1,i+1,k)+img(j+1,i-1,k)+img(j-1,i,k)+img(j-1,i+1,k)+img(j-1,i-1,k)+img(j,i-1,k)+img(j,i+1,k))/9;
                //img2(j,i,k)=((int)(img(j,i,k))+img(j+1,i,k)+img(j+1,i+1,k)+img(j+1,i-1,k)+img(j-1,i,k)+img(j-1,i+1,k)+img(j-1,i-1,k)+img(j,i-1,k)+img(j,i+1,k))/9;
                //or int w=img(j+1,i,k)+img(j+1,i+1,k)+img(j+1,i-1,k)+img(j-1,i,k)+img(j-1,i+1,k)+img(j-1,i-1,k)+img(j,i-1,k)+img(j,i+1,k))/9;
                //يجبر الناتج انه يكون انتيجر وليس انسيند شار السبب ان هنا في اوفر لود ابوريتور بتعمل  روند في حاله ان الرقم تعدي 255 الا في حالتان هما ان الداله امج ترجع للون البكسل انتيجر او اني اعمل متغير كيه زي كده
            }
        }
    }
    img=img2;
}
//add another frame
void resize_image(Image& img)
    {
    cout<<"Enter the new height and width of the image: ";
    int newh,neww;
    cin>>newh>>neww;
    //
    while(true)
    {
    if(newh==0 || neww==0)
    {
    cout<<"pls Enter width and height again  : ";
    cin>>newh>>neww;
    }
    else
    break;
    }
    //
    float hp=img.height*1.0/newh;
    float wp=img.width*1.0/neww;
    Image img2(neww,newh);
    for(int i=0;i<newh;i++)
    {
        for(int j=0;j<neww;j++)
        {
            for(int k=0;k<3;k++)
            {
                img2(j,i,k)=img((int)(j*wp),(int)(i*hp),k);
            }
        }
    }
    img =img2;
    }
        //convert to infrared
void infrared(Image& img)
{
    for(int i=0;i<img.height;i++)
    {
        for(int j=0;j<img.width;j++)
        {
            int avg=img(j,i,0)+img(j,i,1)+img(j,i,2);
            avg/=3;
            avg=255-avg;//invert  black--->white 0,0,0 --> 255,255,255
            img(j,i,0)=255;
            img(j,i,1)=avg;
            img(j,i,2)=avg;
          /*img(j,i,0)=avg;
            img(j,i,1)=0;
            img(j,i,2)=0; */
        }
    }
}
void rotate_filter(Image &image,bool &applied) {
    cout << "Which degree do you want: /90/ /180/ /270/ : ";
    int deg;
    cin >> deg;
     applied=true;
    if (deg == 270) {
        rotate_270(image);
    } else if (deg == 90) {
        rotate_90(image);
    } else if (deg == 180) {
        rotate_180(image);
    } else {
        cout << "Invalid choice!\n";
        applied=false;
    }
}

void image_information(Image &image, string file) {
    cout << "File: " << file << '\n';
    cout << "Image height: " << image.height << " px" << '\n';
    cout << "Image width: " << image.width << " px" << '\n';
}



void dark_light(Image& image,char &val) {
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            for (int k = 0; k < 3; k++) {
                if (val == 'l') {
                    int val = 1.5 * image(i, j, k);
                    image(i, j, k) = min(255, val);
                } else if (val == 'd') {
                    int val = 0.5 * image(i, j, k);
                    image(i, j, k) = image(i, j, k) - val;
                }
                else {
                    break;
                }
            }
        }
    }
}

void invert_image(Image& image) {
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            for (int k = 0; k < 3; k++) {
                image(i, j, k) = 255 - image(i, j, k);
            }
        }
    }
}

void crop_image(Image &image) {
    int x, y, w, h;
    cout << "Enter Starting Point X and Y:\n";
    while (!(cin >> x >> y)) {
        cout << "Invalid input! Please enter numbers only for X and Y: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }


    cout << "Enter width and height (W H):\n";
    while (!(cin >> w >> h)) {
        cout << "Invalid input! Please enter numbers only for Width and Height: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }


    while (x < 0 || y < 0 || w <= 0 || h <= 0 || (x + w) > image.width || (y + h) > image.height) {
        cout << "Invalid boundaries! Please enter valid (x y width height) within image size ("
             << image.width << "x" << image.height << "): ";
        cin >> x >> y >> w >> h;
        while (!(cin >> x >> y >> w >> h)) {
            cout << "Invalid input! Please enter numbers only: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    Image cropped(w, h);
    for (int i = 0; i < w; i++) {
        for (int j = 0; j < h; j++) {
            for (int k = 0; k < 3; k++) {
                cropped(i, j, k) = image(x + i, y + j, k);

            }
        }
    }
    image = cropped;
}


void purple_filter(Image &image){
 for (int i = 0 ; i < image.width; i++) {
  for (int j = 0 ; j < image.height; j++) {
   int r = image(i, j ,0);
   int g = image(i, j, 1);
   int b = image(i, j, 2);
   int newr = min(255 ,50+r) ;
   int newg = g * 0.5 ;
   int newb = min(255, b + 50) ;
   image(i, j, 0) = newr;
   image(i, j, 1) = newg;
   image(i, j, 2) = newb;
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
            int newy = image.width - 1 - i;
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
            int newx = image.height - 1 - j;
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

void resize_for_merge(Image &img, int newh, int neww){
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

void merge_with_resize(Image &image1, Image &image2) {
    int max_h = max(image1.height,image2.height);
    int max_w = max(image1.width,image2.width);
    Image merged_img(max_w, max_h);
    if (image1.height != max_h || image1.width != max_w) {
        resize_for_merge(image1, max_h, max_w);
    }
    if (image2.height != max_h || image2.width != max_w) {
        resize_for_merge(image2, max_h, max_w);
    }
    for (int i = 0; i < max_w; i++) {
        for (int j = 0; j < max_h; j++) {
            for (int k = 0; k < 3; k++) {
                merged_img(i, j, k) = (image1(i , j, k) + image2(i , j, k)) / 2;
            }
        }
    }
    image1 = merged_img;
    image2 = merged_img;
}

void merge_with_crop(Image &image1, Image &image2) {
    int min_h = min(image1.height,image2.height);
    int min_w = min(image1.width,image2.width);
    Image merged_img(min_w, min_h);
    for (int i = 0; i < min_w; i++) {
        for (int j = 0; j < min_h; j++) {
            for (int k = 0; k < 3; k++) {
                merged_img(i, j, k) = (image1(i , j, k) + image2(i , j, k)) / 2;
            }
        }
    }
    image1 = merged_img;
    image2 = merged_img;
}

void sunlight(Image &image) {
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            image(i, j, 0) = min(255, (int)(image(i, j, 0) * 1.25));
            image(i, j, 1) = min(255, (int)(image(i, j, 1) * 1.05));
            image(i, j, 2) = min(255, (int)(image(i, j, 2) * 0.85));
        }
    }
}
//part 2 by refaai
//warning our image class reads x as columns and y as rows the make when replacing i and j
void detect_imageedges(Image &image) {
    Image orignal= image;
    int sharp_jump=30;

    for (int i = 0; i < image.width-1; i++) {
        for (int j = 0; j < image.height-1; j++) {
            int current=0;
            int right=0;
            int bottom=0;
            for (int c = 0; c < 3; c++) {
                current+=orignal(i, j, c);
                right+=orignal(i+1, j, c);
                bottom+=orignal(i, j+1, c);


            }
            current/=3;
            right/=3;
            bottom/=3;

            int hor_diff=abs(current-right);
            int ver_diff=abs(current-bottom);
            int diff_sum=hor_diff+ver_diff;
            int channel_color;
            if (diff_sum>=sharp_jump){ channel_color=0;}
            else {channel_color=255 ;}
            image(i,j,0)=channel_color;
            image(i,j,1)=channel_color;
            image(i,j,2)=channel_color;
        }
    }
}

void  old_tv(Image &image) {
    int shift=3;
    Image new_image(image.width-15, image.height-15);
    for (int i = 0; i < new_image.width; i++) {
    for (int j = 0; j < new_image.height; j++) {

        int redj=max(0,j-shift);
        int bluej=min(new_image.height-1,j+shift);

        if (j%2==0) {
            new_image(i,redj,0)=image(i,j,0)*0.60f;
            new_image(i,j,1)=image(i,j,1)*0.60f;
            new_image(i,bluej,2)=image(i,j,2)*0.60f;
        }
    }

    }
    image = new_image;
}
