
#include <iostream>
using namespace std;
#include "Image_Class.h"

void fliter4()
{
    string filename1, filename2;
    cin >> filename1;
    Image img1(filename1);
    cin >> filename2;
    Image img2(filename2);
    Image small("small");
    Image large("large");
    Image newImg;
    if (img1.height != img2.height && img1.width != img2.width)
    {
        if (img1.width < img2.width)
        {
            small = img1;
            large = img2;
        }
        else
        {
            small = img2;
            large = img1;
        }
        int new_width = max(img1.width, img2.width);
        int new_height = max(img1.height, img2.height);

        Image newImg(new_width, new_height);

        float scale_x = (float)small.width / new_width;
        float scale_y = (float)small.height / new_height;

        for (int i = 0; i < new_width; i++)
        {
            for (int j = 0; j < new_height; j++)
            {

                int oldX = int(i * scale_x + 0.5);
                int oldY = int(j * scale_y + 0.5);

                if (oldX >= small.width)
                    oldX = small.width - 1;
                if (oldY >= small.height)
                    oldY = small.height - 1;

                for (int k = 0; k < 3; k++)
                {
                    newImg(i, j, k) = small(oldX, oldY, k);
                }
            }
        }

        newImg.saveImage("resized_img.jpg");
    }
    int mwidth = max(img1.width, img2.width);
    int mheight = max(img1.height, img2.height);
    Image merge(mwidth, mheight);
    for (int i = 0; i < mwidth; i++)
    {
        for (int j = 0; j < mheight; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                if (img1.width == img2.width)
                    merge(i, j, k) = (img1(i, j, k) + img2(i, j, k)) / 2;
                else
                    merge(i, j, k) = (newImg(i, j, k) + large(i, j, k)) / 2;
            }
        }
    }

    cout << "Pls enter image name to store new image\n";
    cout << "and specify extension .jpg, .bmp, .png, .tga: ";

    string o;
    while (true)
    {
        cin >> o;
        bool flag = false;
        for (int i = 0; i < o.length(); i++)
        {
            if (o[i] == '.')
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
    merge.saveImage(o);
    cout << "Done";
}

int main()
{
    fliter4();
}