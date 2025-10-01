// A demo for merging two images with different size handling options

#include <iostream>
using namespace std;
#include "library/Image_Class.h"

int main() {
  string filename1, filename2;
  cout << "Pls enter first image name to merge: ";
  cin >> filename1;
  cout << "Pls enter second image name to merge: ";
  cin >> filename2;

  Image image1(filename1);
  Image image2(filename2);

  cout << "Image 1 dimensions: " << image1.width << " x " << image1.height
       << endl;
  cout << "Image 2 dimensions: " << image2.width << " x " << image2.height
       << endl;

  int choice;
  cout << "Choose merge method:\n";
  cout << "1. Resize smaller image to match larger image\n";
  cout << "2. Merge common area (crop to smaller dimensions)\n";
  cout << "Enter your choice (1 or 2): ";
  cin >> choice;

  Image mergedImage;

  if (choice == 1) {
    // Resize smaller image to match larger image
    int maxWidth = max(image1.width, image2.width);
    int maxHeight = max(image1.height, image2.height);

    // Resize image1 if needed
    if (image1.width != maxWidth || image1.height != maxHeight) {
      Image resized1(maxWidth, maxHeight);
      for (int i = 0; i < maxWidth; i++) {
        for (int j = 0; j < maxHeight; j++) {
          int origI = (i * image1.width) / maxWidth;
          int origJ = (j * image1.height) / maxHeight;
          for (int k = 0; k < image1.channels; k++) {
            resized1(i, j, k) = image1(origI, origJ, k);
          }
        }
      }
      image1 = resized1;
    }

    // Resize image2 if needed
    if (image2.width != maxWidth || image2.height != maxHeight) {
      Image resized2(maxWidth, maxHeight);
      for (int i = 0; i < maxWidth; i++) {
        for (int j = 0; j < maxHeight; j++) {
          int origI = (i * image2.width) / maxWidth;
          int origJ = (j * image2.height) / maxHeight;
          for (int k = 0; k < image2.channels; k++) {
            resized2(i, j, k) = image2(origI, origJ, k);
          }
        }
      }
      image2 = resized2;
    }

    // Create merged image
    mergedImage = Image(maxWidth, maxHeight);
    for (int i = 0; i < maxWidth; i++) {
      for (int j = 0; j < maxHeight; j++) {
        for (int k = 0; k < image1.channels; k++) {
          // Average the pixel values
          mergedImage(i, j, k) = (image1(i, j, k) + image2(i, j, k)) / 2;
        }
      }
    }
    cout << "Images resized and merged! Final size: " << maxWidth << " x "
         << maxHeight << endl;
  } else if (choice == 2) {
    // Merge common area (crop to smaller dimensions)
    int minWidth = min(image1.width, image2.width);
    int minHeight = min(image1.height, image2.height);

    mergedImage = Image(minWidth, minHeight);
    for (int i = 0; i < minWidth; i++) {
      for (int j = 0; j < minHeight; j++) {
        for (int k = 0; k < image1.channels; k++) {
          // Average the pixel values from common area
          mergedImage(i, j, k) = (image1(i, j, k) + image2(i, j, k)) / 2;
        }
      }
    }
    cout << "Images merged using common area! Final size: " << minWidth << " x "
         << minHeight << endl;
  } else {
    cout << "Invalid choice! No merge applied.\n";
    return 1;
  }

  cout << "Pls enter image name to store merged image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";

  cin >> filename1;
  mergedImage.saveImage(filename1);

  cout << "Merge completed successfully!\n";
  return 0;
}
