// A demo for flipping images horizontally or vertically

#include <iostream>
using namespace std;
#include "library/Image_Class.h"

int main() {
  string filename;
  cout << "Pls enter image name to flip: ";
  cin >> filename;

  Image image(filename);

  int choice;
  cout << "Choose flip type:\n";
  cout << "1. Horizontal flip (left-right)\n";
  cout << "2. Vertical flip (top-bottom)\n";
  cout << "Enter your choice (1 or 2): ";
  cin >> choice;

  if (choice == 1) {
    // Horizontal flip (left-right)
    for (int i = 0; i < image.width / 2; i++) {
      for (int j = 0; j < image.height; j++) {
        for (int k = 0; k < image.channels; k++) {
          // Swap pixels horizontally
          unsigned char temp = image(i, j, k);
          image(i, j, k) = image(image.width - 1 - i, j, k);
          image(image.width - 1 - i, j, k) = temp;
        }
      }
    }
    cout << "Image flipped horizontally!\n";
  } else if (choice == 2) {
    // Vertical flip (top-bottom)
    for (int i = 0; i < image.width; i++) {
      for (int j = 0; j < image.height / 2; j++) {
        for (int k = 0; k < image.channels; k++) {
          // Swap pixels vertically
          unsigned char temp = image(i, j, k);
          image(i, j, k) = image(i, image.height - 1 - j, k);
          image(i, image.height - 1 - j, k) = temp;
        }
      }
    }
    cout << "Image flipped vertically!\n";
  } else {
    cout << "Invalid choice! No flip applied.\n";
  }

  cout << "Pls enter image name to store new image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";

  cin >> filename;
  image.saveImage(filename);

  return 0;
}
