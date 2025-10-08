#include "image_class.h"
#include <iostream>
using namespace std;
void q2() {
    string name;

    cout << "🔹 Enter the image name: ";
    cin >> name;

    Image img(name);

    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            for (int k = 0; k < img.channels; k++) {

                img(i, j, k) = img(i, j, 0);

                if (img(i, j, k) > 128) {
                    img(i, j, k) = 255;
                } else {
                    img(i, j, k) = 0;
                }
            }
        }
    }

    img.saveImage("black_and_white.jpg");
    cout << "✅ Image converted to black & white and saved as black_and_white.jpg" << endl;
}

void q5() {
    string name;
    cout << "🔹 Enter the image name: ";
    cin >> name;

    Image img(name);
    Image temp;
    temp.loadNewImage("arrow.jpg");

    char flip;
    cout << "🔄 Enter flip direction (h = horizontal, v = vertical): ";
    cin >> flip;

    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            for (int k = 0; k < img.channels; k++) {

                if (flip == 'h') {
                    temp(i, j, k) = img(img.width - 1 - i, j, k);
                } else if (flip == 'v') {
                    temp(i, j, k) = img(i, img.height - 1 - j, k);
                }
            }
        }
    }

    if (flip == 'h')
        temp.saveImage("flipped_horizontal.jpg");
    else
        temp.saveImage("flipped_vertical.jpg");

    cout << "✅ Image flipped successfully and saved with the new name." << endl;
}

void filter8() {
    string name;
    cout << "Enter the image name: ";
    cin >> name;

    Image img(name);

    int x, y, w, h;
    cout << "Enter starting point (x y) and crop size (w h): ";
    cin >> x >> y >> w >> h;

    if (x + w > img.width) w = img.width - x;
    if (y + h > img.height) h = img.height - y;

    Image cropped(w, h);

    for (int i = 0; i < w; i++) {
        for (int j = 0; j < h; j++) {
            for (int k = 0; k < img.channels; k++) {
                cropped(i, j, k) = img(x + i, y + j, k);
            }
        }
    }

    cropped.saveImage("cropped_img.jpg");
    cout << "✅ Crop filter applied successfully!\n";


}

void q11() {
    string name;
    cout << "Enter the image name: ";
    cin >> name;

    Image img(name);

    int new_width, new_height;
    cout << "Enter new width: ";
    cin >> new_width;
    cout << "Enter new height: ";
    cin >> new_height;


    Image newImg(new_width, new_height);


    float scale_x = (float)img.width /new_width;
    float scale_y = (float)img.height / new_height;


    for (int i = 0; i < new_width; i++) {
        for (int j = 0; j <new_height; j++) {


            int oldX = int(i * scale_x + 0.5);
            int oldY = int(j *scale_y + 0.5);

            if (oldX >= img.width) oldX = img.width - 1;
            if (oldY >= img.height) oldY = img.height - 1;


            for (int k = 0; k < img.channels; k++) {
                newImg(i, j, k) = img(oldX, oldY, k);
            }
        }
    }

    newImg.saveImage("resized_img.jpg");
    cout << "✅ Done! Image saved as resized_img.jpg" << endl;
}








/*this bonus for  student
 Name :Mohamed Atef Abdelwhab Abdelmotalb
 ID:20242291
 */
void q13() {
    string name;
    cout << "Enter the image name: ";
    cin >> name;

    Image img(name);

    float factor_r = 1.3;
    float factor_g = 1.3;
    float factor_b =.8;

    for (int i = 0; i < img.width; i++) {
        for (int j = 0; j < img.height; j++) {
            int r = img(i, j, 0) * factor_r;
            int g = img(i, j, 1) * factor_g;
            int b = img(i, j, 2) * factor_b;


            if (r > 255) r = 255;
            if (g > 255) g = 255;
            if (b > 255) b = 255;

            img(i, j, 0) = r;
            img(i, j, 1) = g;
            img(i, j, 2) = b;
        }
    }
    img.saveImage("warm_img.jpg");
}
int main() {
    filter8();

}

// TIP See CLion help at <a
// href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>.
//  Also, you can try interactive lessons for CLion by selecting
//  'Help | Learn IDE Features' from the main menu.