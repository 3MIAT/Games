// A demo for blurring images to reduce detail and create smoother appearance

#include <iostream>
using namespace std;
#include "library/Image_Class.h"

int main() {
  string filename;
  cout << "Pls enter image name to blur: ";
  cin >> filename;

  Image image(filename);

  cout << "Original image dimensions: " << image.width << " x " << image.height
       << endl;

  int kernelSize = 20;
  cout << "Applying blur..." << endl;

  // Create blurred image
  Image blurredImage(image.width, image.height);

  // Apply Gaussian blur kernel
  int halfKernel = kernelSize / 2;

  for (int i = halfKernel; i < image.width - halfKernel; i++) {
    for (int j = halfKernel; j < image.height - halfKernel; j++) {
      for (int k = 0; k < image.channels; k++) {
        int sum = 0;
        int count = 0;

        // Apply blur kernel
        for (int ki = -halfKernel; ki <= halfKernel; ki++) {
          for (int kj = -halfKernel; kj <= halfKernel; kj++) {
            sum += image(i + ki, j + kj, k);
            count++;
          }
        }

        // Average the values
        blurredImage(i, j, k) = sum / count;
      }
    }
  }

  // Handle border pixels by copying from original
  for (int i = 0; i < image.width; i++) {
    for (int j = 0; j < image.height; j++) {
      if (i < halfKernel || i >= image.width - halfKernel || j < halfKernel ||
          j >= image.height - halfKernel) {
        for (int k = 0; k < image.channels; k++) {
          blurredImage(i, j, k) = image(i, j, k);
        }
      }
    }
  }

  cout << "Blur applied successfully!" << endl;
  cout << "Kernel size: " << kernelSize << "x" << kernelSize << endl;

  cout << "Pls enter image name to store blurred image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";

  cin >> filename;
  blurredImage.saveImage(filename);

  cout << "Blur filter applied successfully!\n";
  return 0;
}
