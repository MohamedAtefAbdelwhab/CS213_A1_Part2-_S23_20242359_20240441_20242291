#define _CRT_SECURE_NO_WARNINGS
#include "Image_Class.h"
#include <iostream>
using namespace std;

// Function prototypes
void invert_q3(Image& img);
Image rotate_q6(Image& img, int angle);
void frame_q9(Image& img, int type);
void blur_q12(Image& img, int r);

void invert_q3(Image& img) {
    for (int i = 0; i < img.width * img.height * 3; i++) {
        img.imageData[i] = 255 - img.imageData[i];
    }
}
Image rotate_q6(Image& img, int angle) {
    int w = img.width, h = img.height;
    Image result(h, w);

    if (angle == 180) result = Image(w, h);

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int nx, ny;
            if (angle == 90) { nx = h - 1 - y; ny = x; }
            else if (angle == 180) { nx = w - 1 - x; ny = h - 1 - y; }
            else { nx = y; ny = w - 1 - x; }

            for (int c = 0; c < 3; c++) {
                result(nx, ny, c) = img(x, y, c);
            }
        }
    }
    return result;
}

void frame_q9(Image& img, int type) {
    int t = 30;
    Image framed(img.width + 2 * t, img.height + 2 * t);

    for (int y = 0; y < framed.height; y++) {
        for (int x = 0; x < framed.width; x++) {
            if (x < t || x >= framed.width - t || y < t || y >= framed.height - t) {
                if (type == 1 || (x / 10 + y / 10) % 2 == 0) {
                    framed(x, y, 0) = 255;
                    framed(x, y, 1) = 255;
                    framed(x, y, 2) = 255;
                }
                else {
                    framed(x, y, 0) = 255;
                    framed(x, y, 1) = 215;
                    framed(x, y, 2) = 0;
                }
            }
            else {
                for (int c = 0; c < 3; c++) {
                    framed(x, y, c) = img(x - t, y - t, c);
                }
            }
        }
    }
    img = framed;
}
void blur_q12(Image& img, int r) {
    Image temp(img.width, img.height);
    for (int y = 0; y < img.height; y++) {
        for (int x = 0; x < img.width; x++) {
            int rs = 0, gs = 0, bs = 0, cnt = 0;
            for (int dy = -r; dy <= r; dy++) {
                for (int dx = -r; dx <= r; dx++) {
                    int nx = x + dx, ny = y + dy;
                    if (nx >= 0 && nx < img.width && ny >= 0 && ny < img.height) {
                        rs += img(nx, ny, 0); 
                        gs += img(nx, ny, 1); 
                        bs += img(nx, ny, 2); 
                        cnt++;
                    }
                }
            }
            temp(x, y, 0) = rs / cnt; 
            temp(x, y, 1) = gs / cnt; 
            temp(x, y, 2) = bs / cnt;
        }
    }
    img = temp;
}

int main() {
}
