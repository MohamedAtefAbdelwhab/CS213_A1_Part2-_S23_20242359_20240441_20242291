
#include <iostream>
using namespace std;
#include "Image_Class.h"

void fliter8()
{
    string filename;
    cout << "Enter colored image name with extension to crop: ";
    cin >> filename;
    Image img(filename);
    
    cout << "Enter Wx, Hx, Wy, Hy\n";
    int x, y, W, H;
    cin >> x >> y >> W >> H;
    int d = 0, m = 0;
    Image cropped(W, H);

    for (int i = x; i < x + W; i++) // row
    {
        for (int j = y; j < y + H; j++) // column
        {
            for (int k = 0; k < 3; k++)
                cropped(m, d, k) = img(i, j, k);
            d++;
        }
        m++;
        d = 0;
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
    cropped.saveImage(filename);
    cout << "Done";
}
int main()
{
    fliter8();
}