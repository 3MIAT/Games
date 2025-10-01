// A demo for converting image to black and white

#include <iostream>
using namespace std;
#include "library/Image_Class.h"

int main() {
  string filename;
  cout << "Pls enter colored image name to turn to black and white: ";
  cin >> filename;

  Image image(filename);

  for (int i = 0; i < image.width; i++) {
    for (int j = 0; j < image.height; j++) {
      int sum = 0;
      for (int k = 0; k < image.channels; k++) {
        sum += image(i, j, k);
      }
      int avg = sum / image.channels;

      unsigned char color;

      if (avg >= 128) {
        color = 255; // White
      } else {
        color = 0; // Black
      }
      for (int k = 0; k < image.channels; k++) {
        image(i, j, k) = color;
      }
    }
  }

  cout << "Pls enter image name to store new image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";

  cin >> filename;
  image.saveImage(filename);

  return 0;
}