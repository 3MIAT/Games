#include "GrayScale.h"
#include "Image_Class.h"

void GrayScale(Image& image) {
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            int sum = 0;
            for (int k = 0; k < image.channels; k++) {
                sum += image(i, j, k);
            }
            unsigned char avg = sum / image.channels;
            for (int k = 0; k < image.channels; k++) {
                image(i, j, k) = avg;
            }
        }
    }
}
