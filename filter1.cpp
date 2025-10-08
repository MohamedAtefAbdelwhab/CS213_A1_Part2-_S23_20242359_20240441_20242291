
#include <iostream>
using namespace std;
#include "Image_Class.h"
void filter1()
{
    string filename;
    cout << "Enter colored image name with extension to turn to gray scale: ";
    cin >> filename;
    Image img(filename);
    for (int i = 0; i < img.width; i++)
    {
        for (int j = 0; j < img.height; j++)
        {
            float avr = 0;

            for (int k = 0; k < 3; k++)
            {
                avr += img(i, j, k);
            }
            avr /= 3;
            img(i, j, 0) = avr;
            img(i, j, 1) = avr;
            img(i, j, 2) = avr;
        }
    }

    cout << "Pls enter image name to store new image\n";
    cout << "and specify extension .jpg, .bmp, .png, .tga: ";

    while (true)
    {
        cin >> filename;
        bool flag = false;
        for (int i = 0; i < filename.length(); i++)
        {
            if (filename[i] == '.')
            {
                flag = true;
                break;
            }
        }
        if (flag)
            break;
        else
        {
            cout << "You should specify extension from this: .jpg, .bmp, .png, .tga: ";
        }
    }
    img.saveImage(filename);
    cout << "Done";
}
int main()
{
    // Convert image to gray scale
}
