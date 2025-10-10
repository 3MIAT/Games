// A demo for darkening or lightening images by 50%

#include <iostream>
using namespace std;
#include "library/Image_Class.h"

int main() {
  string filename;
  cout << "Pls enter image name to darken or lighten: ";
  cin >> filename;

  Image image(filename);

  int choice;
  cout << "Choose adjustment type:\n";
  cout << "1. Darken image by 50%\n";
  cout << "2. Lighten image by 50%\n";
  cout << "Enter your choice (1 or 2): ";
  cin >> choice;

  if (choice == 1) {
    // Darken image by 50%
    for (int i = 0; i < image.width; i++) {
      for (int j = 0; j < image.height; j++) {
        for (int k = 0; k < image.channels; k++) {
          // Reduce pixel value by 50%
          image(i, j, k) = image(i, j, k) * 0.5;
        }
      }
    }
    cout << "Image darkened by 50%!" << endl;
  } else if (choice == 2) {
    // Lighten image by 50%
    for (int i = 0; i < image.width; i++) {
      for (int j = 0; j < image.height; j++) {
        for (int k = 0; k < image.channels; k++) {
          // Increase pixel value by 50% (but cap at 255)
          int newValue = image(i, j, k) * 1.5;
          if (newValue > 255) {
            newValue = 255;
          }
          image(i, j, k) = newValue;
        }
      }
    }
    cout << "Image lightened by 50%!" << endl;
  } else {
    cout << "Invalid choice! No adjustment applied.\n";
    return 1;
  }

  cout << "Pls enter image name to store adjusted image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";

  cin >> filename;
  image.saveImage(filename);

  cout << "Darken/Lighten filter applied successfully!\n";
  return 0;
}
