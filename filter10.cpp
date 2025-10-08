#include <iostream>
using namespace std;
#include "Image_Class.h"
void filter10()
{
    string filename;
    cout << "Enter  image name with extension for detecting the image edges: ";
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
            if (avr / 3 >= 127)
            {
                img(i, j, 0) = 255;
                img(i, j, 1) = 255;
                img(i, j, 2) = 255;
            }
            else
            {
                img(i, j, 0) = 0;
                img(i, j, 1) = 0;
                img(i, j, 2) = 0;
            }
        }
    }
    Image edged(img.width, img.height);
    for (int i = 1; i < img.width ; i++)
    {
        for (int j = 1; j < img.height; j++)
        {
            if (img(i - 1, j - 1, 0) != img(i, j - 1, 0) || img(i - 1, j - 1, 0) != img(i - 1, j, 0))
            {
                edged(i, j, 0) = 0;
                edged(i, j, 1) = 0;
                edged(i, j, 2) = 0;
            }
            else
            {
                edged(i, j, 0) = 255;
                edged(i, j, 1) = 255;
                edged(i, j, 2) = 255;
            }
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
        edged.saveImage(filename);
        cout << "Done";
    }
    int main()
    {
        filter10();
    }