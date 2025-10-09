#define _CRT_SECURE_NO_WARNINGS
#include "Image_Class.h"
#include <iostream>
using namespace std;

/*
    1 - Moumen Khaled Mahmoud      20242349     q3,6,9,12       section 3
    2- Mazen Ahmed Fathy           20240441     q1,4,7,10       section 34
    3- Mohamed Atef Abdelwahab     20242291     q2,5,8,11,13 bonus   section 23
*/
/*  
youtube link:https://youtu.be/84W4fA73zTE
github link:https://github.com/MohamedAtefAbdelwhab/CS213_A1_Part2-_S23_20242359_20240441_20242291.git
.docx link: https://docs.google.com/document/d/17o8wQQ9PBDeOnaB9mVRRbUU6anh6HmIu/edit?usp=sharing&ouid=118164444439651458613&rtpof=true&sd=true

*/
// Function prototypes
void invert_q3(Image& img);
Image rotate_q6(Image& img, int angle);
void frame_q9(Image& img, int type);
void blur_q12(Image& img, int r);
void filter1(Image& img);  // Grayscale
void filter8(Image& img);  // Crop
void q2(Image& img);       // Black & White
void q5(Image& img);       // Flip
void q7(Image& img);       // Darken and Lighten
void q11(Image& img);      // Resize
void filter4(Image& img);  // Merge
void filter10(Image& img); // Edge Detection
void q13(Image& img);

void invert_q3(Image& img)
{
    for (int i = 0; i < img.width * img.height * 3; i++)
    {
        img.imageData[i] = 255 - img.imageData[i];
    }
}

Image rotate_q6(Image& img, int angle)
{
    int w = img.width, h = img.height;
    Image result(h, w);

    if (angle == 180)
        result = Image(w, h);

    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            int nx, ny;
            if (angle == 90)
            {
                nx = h - 1 - y;
                ny = x;
            }
            else if (angle == 180)
            {
                nx = w - 1 - x;
                ny = h - 1 - y;
            }
            else
            {
                nx = y;
                ny = w - 1 - x;
            }

            for (int c = 0; c < 3; c++)
            {
                result(nx, ny, c) = img(x, y, c);
            }
        }
    }
    return result;
}

void frame_q9(Image& img, int type)
{
    int t = 30;
    Image framed(img.width + 2 * t, img.height + 2 * t);

    for (int y = 0; y < framed.height; y++)
    {
        for (int x = 0; x < framed.width; x++)
        {
            if (x < t || x >= framed.width - t || y < t || y >= framed.height - t)
            {
                if (type == 1 || (x / 10 + y / 10) % 2 == 0)
                {
                    framed(x, y, 0) = 255;
                    framed(x, y, 1) = 255;
                    framed(x, y, 2) = 255;
                }
                else
                {
                    framed(x, y, 0) = 255;
                    framed(x, y, 1) = 215;
                    framed(x, y, 2) = 0;
                }
            }
            else
            {
                for (int c = 0; c < 3; c++)
                {
                    framed(x, y, c) = img(x - t, y - t, c);
                }
            }
        }
    }
    img = framed;
}

void blur_q12(Image& img, int r)
{
    Image temp(img.width, img.height);
    for (int y = 0; y < img.height; y++)
    {
        for (int x = 0; x < img.width; x++)
        {
            int rs = 0, gs = 0, bs = 0, cnt = 0;
            for (int dy = -r; dy <= r; dy++)
            {
                for (int dx = -r; dx <= r; dx++)
                {
                    int nx = x + dx, ny = y + dy;
                    if (nx >= 0 && nx < img.width && ny >= 0 && ny < img.height)
                    {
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

void filter1(Image& img)
{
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
    cout << "Grayscale filter applied successfully!\n";
}

void filter8(Image& img) {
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

    img = cropped;
    cout << "✅ Crop filter applied successfully!\n";
}

void q2(Image& img)
{
    for (int i = 0; i < img.width; i++)
    {
        for (int j = 0; j < img.height; j++)
        {
            for (int k = 0; k < img.channels; k++)
            {
                img(i, j, k) = img(i, j, 0);
                if (img(i, j, k) > 128)
                {
                    img(i, j, k) = 255;
                }
                else
                {
                    img(i, j, k) = 0;
                }
            }
        }
    }
    cout << "Black & White filter applied successfully!\n";
}

void q5(Image& img)
{
    char flip_dir;
    cout << "Enter flip direction (h for horizontal, v for vertical): ";
    cin >> flip_dir;

    Image temp(img.width, img.height);

    for (int i = 0; i < img.width; i++)
    {
        for (int j = 0; j < img.height; j++)
        {
            for (int k = 0; k < img.channels; k++)
            {
                if (flip_dir == 'h')
                {
                    temp(i, j, k) = img(img.width - 1 - i, j, k);
                }
                else if (flip_dir == 'v')
                {
                    temp(i, j, k) = img(i, img.height - 1 - j, k);
                }
            }
        }
    }
    img = temp;
    cout << "Flip filter applied successfully!\n";
}

void q7(Image& img)
{
    int light_or_dark;
    cout << "Choose brightness option (0 = lighten, 1 = darken): ";
    cin >> light_or_dark;

    for (int i = 0; i < img.width; i++)
    {
        for (int j = 0; j < img.height; j++)
        {
            for (int k = 0; k < img.channels; k++)
            {
                int light = 0;
                if (light_or_dark)
                {
                    light = 0.5 * img(i, j, k);
                }
                else
                {
                    light = 1.5 * img(i, j, k);
                }
                if (light > 255)
                    light = 255;
                if (light < 0)
                    light = 0;
                img(i, j, k) = light;
            }
        }
    }
    cout << "Brightness filter applied successfully!\n";
}

void q11(Image& img)
{
    int new_width, new_height;
    cout << "Enter new width: ";
    cin >> new_width;
    cout << "Enter new height: ";
    cin >> new_height;

    Image newImg(new_width, new_height);
    float scale_x = (float)img.width / new_width;
    float scale_y = (float)img.height / new_height;

    for (int i = 0; i < new_width; i++)
    {
        for (int j = 0; j < new_height; j++)
        {
            int oldX = int(i * scale_x + 0.5);
            int oldY = int(j * scale_y + 0.5);
            if (oldX >= img.width)
                oldX = img.width - 1;
            if (oldY >= img.height)
                oldY = img.height - 1;
            for (int k = 0; k < img.channels; k++)
            {
                newImg(i, j, k) = img(oldX, oldY, k);
            }
        }
    }
    img = newImg;
    cout << "Resize filter applied successfully!\n";
}

void filter4(Image& img)
{
    string filename2;
    cout << "Enter second image name to merge with: ";
    cin >> filename2;

    Image img2(filename2);
    Image small, large, resizedSmall;
    bool resized = false;

    if (img.width != img2.width || img.height != img2.height)
    {
        if (img.width * img.height < img2.width * img2.height)
        {
            small = img;
            large = img2;
        }
        else
        {
            small = img2;
            large = img;
        }

        int nwidth = large.width;
        int nheight = large.height;
        resizedSmall = Image(nwidth, nheight);

        float yscale = (float)small.height / nheight;
        float xscale = (float)small.width / nwidth;

        for (int x = 0; x < nwidth; x++)
        {
            for (int y = 0; y < nheight; y++)
            {
                int oldX = int(x * xscale + 0.5);
                int oldY = int(y * yscale + 0.5);
                if (oldX >= small.width)
                    oldX = small.width - 1;
                if (oldY >= small.height)
                    oldY = small.height - 1;
                for (int c = 0; c < 3; c++)
                    resizedSmall(x, y, c) = small(oldX, oldY, c);
            }
        }
        resized = true;
        cout << "The image has been resized for merging.\n";
    }

    int finalw = max(img.width, img2.width);
    int finalh = max(img.height, img2.height);
    Image merged(finalw, finalh);

    for (int x = 0; x < finalw; x++)
    {
        for (int y = 0; y < finalh; y++)
        {
            for (int c = 0; c < 3; c++)
            {
                if (resized)
                {
                    merged(x, y, c) = (resizedSmall(x, y, c) + large(x, y, c)) / 2;
                }
                else
                {
                    merged(x, y, c) = (img(x, y, c) + img2(x, y, c)) / 2;
                }
            }
        }
    }
    img = merged;
    cout << "Merge filter applied successfully!\n";
}

void filter10(Image& img)
{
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
    for (int i = 1; i < img.width; i++)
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
    img = edged;
    cout << "Edge detection filter applied successfully!\n";
}

/*this bonus for  student
 Name :Mohamed Atef Abdelwhab Abdelmotalb
 ID:20242291
 */
void q13(Image& img)
{
    float factor_r = 1.3;
    float factor_g = 1.3;
    float factor_b = 0.8;

    for (int i = 0; i < img.width; i++)
    {
        for (int j = 0; j < img.height; j++)
        {
            int r = img(i, j, 0) * factor_r;
            int g = img(i, j, 1) * factor_g;
            int b = img(i, j, 2) * factor_b;

            if (r > 255)
                r = 255;
            if (g > 255)
                g = 255;
            if (b > 255)
                b = 255;

            img(i, j, 0) = r;
            img(i, j, 1) = g;
            img(i, j, 2) = b;
        }
    }
    cout << "Warm filter applied successfully!\n";
}

int main()
{
    string input_filename, output_filename;
    int choice;

    cout << "=== Image Filter Application ===\n";
    cout << "Enter input image name: ";
    cin >> input_filename;

    Image img(input_filename);
    bool image_modified = false;

    do
    {
        cout << "\n";
        cout << "+----------------------------------------------------+\n";
        cout << "|                FILTER MENU                        |\n";
        cout << "+----------------------------------------------------+\n";
        cout << "| [1]  Grayscale       [8]  Crop                   |\n";
        cout << "| [2]  Black & White   [9]  Frame                  |\n";
        cout << "| [3]  Invert          [10] Edge Detection         |\n";
        cout << "| [4]  Merge           [11] Resize                 |\n";
        cout << "| [5]  Flip            [12] Blur                   |\n";
        cout << "| [6]  Rotate          [13] Warm Filter            |\n";
        cout << "| [7]  Brightness                                  |\n";
        cout << "|                                                   |\n";
        cout << "| [0]  SAVE AND EXIT                              |\n";
        cout << "+----------------------------------------------------+\n";
        cout << "Choose filter: ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            filter1(img);
            image_modified = true;
            break;
        case 2:
            q2(img);
            image_modified = true;
            break;
        case 3:
            invert_q3(img);
            image_modified = true;
            cout << "Invert filter applied successfully!\n";
            break;
        case 4:
            filter4(img);
            image_modified = true;
            break;
        case 5:
            q5(img);
            image_modified = true;
            break;
        case 6:
        {
            int angle;
            cout << "Enter rotation angle (90, 180, 270): ";
            cin >> angle;
            img = rotate_q6(img, angle);
            image_modified = true;
            cout << "Rotate filter applied successfully!\n";
        }
        break;
        case 7:
            q7(img);
            image_modified = true;
            break;
        case 8:
            filter8(img);
            image_modified = true;
            break;
        case 9:
        {
            int frame_type;
            cout << "Enter frame type (1=Simple, 2=Decorated): ";
            cin >> frame_type;
            frame_q9(img, frame_type);
            image_modified = true;
            cout << "Frame filter applied successfully!\n";
        }
        break;
        case 10:
            filter10(img);
            image_modified = true;
            break;
        case 11:
            q11(img);
            image_modified = true;
            break;
        case 12:
        {
            int blur_degree;
            cout << "Enter blur degree (1-10): ";
            cin >> blur_degree;
            blur_q12(img, blur_degree);
            image_modified = true;
            cout << "Blur filter applied successfully!\n";
        }
        break;
        case 13:
            q13(img);
            image_modified = true;
            break;
        case 0:
            if (image_modified)
            {
                cout << "Enter output filename with extension: ";
                cin >> output_filename;
                img.saveImage(output_filename);
                cout << "Image saved as: " << output_filename << endl;
            }
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid choice! Please try again.\n";
            break;
        }
        if (choice != 0)
        {
            char continue_choice;
            cout << "\nDo you want to apply another filter? (y/n): ";
            cin >> continue_choice;
            if (continue_choice == 'n' || continue_choice == 'N')
            {
                if (image_modified)
                {
                    char save_choice;
                    bool valid_input = false;

                    while (!valid_input)
                    {
                        cout << "Do you want to save changes to the original image? (y/n): ";
                        cin >> save_choice;

                        if (save_choice == 'y' || save_choice == 'Y')
                        {
                            img.saveImage(input_filename);
                            cout << "Changes saved to original image: " << input_filename << endl;
                            valid_input = true;
                        }
                        else if (save_choice == 'n' || save_choice == 'N')
                        {
                            cout << "Enter output filename with extension: ";
                            cin >> output_filename;
                            img.saveImage(output_filename);
                            cout << "Image saved as: " << output_filename << endl;
                            valid_input = true;
                        }
                        else
                        {
                            cout << "Invalid input! Please enter 'y' for yes or 'n' for no." << endl;
                        }
                    }
                }
                choice = 0;
            }
        }

    } while (choice != 0);
}

