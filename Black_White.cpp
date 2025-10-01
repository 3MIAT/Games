#include "Image_Class.h"
#include "BlackAndWhite.h"

void BlackAndWhite(Image& image)
{
    for (int i = 0; i < image.width; i++)
    {
        for (int j = 0; j < image.height; j++)
        {
            int sum = 0;
            for (int k = 0; k < image.channels; k++)
            {
                sum += image(i, j, k);
            }
            int avg = sum / image.channels;

            unsigned char color;

            if (avg >= 128)
            {
                color = 255;
            }
            else
            {
                color = 0;
            }
            for (int  k = 0; k < image.channels; k++)
            {
                image(i, j, k) = color;
            }
        }
    }
}