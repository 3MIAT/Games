// A demo for rotating images by 90°, 180°, or 270° clockwise

#include <iostream>
using namespace std;
#include "library/Image_Class.h"

int main() {
  string filename;
  cout << "Pls enter image name to rotate: ";
  cin >> filename;

  Image image(filename);

  int choice;
  cout << "Choose rotation angle:\n";
  cout << "1. 90° clockwise\n";
  cout << "2. 180° clockwise\n";
  cout << "3. 270° clockwise (90° counter-clockwise)\n";
  cout << "Enter your choice (1, 2, or 3): ";
  cin >> choice;

  Image rotatedImage;

  if (choice == 1) {
    // 90° clockwise rotation
    rotatedImage = Image(image.height, image.width);
    for (int i = 0; i < image.width; i++) {
      for (int j = 0; j < image.height; j++) {
        for (int k = 0; k < image.channels; k++) {
          // (i,j) -> (j, width-1-i)
          rotatedImage(j, image.width - 1 - i, k) = image(i, j, k);
        }
      }
    }
    cout << "Image rotated 90° clockwise! New size: " << image.height << " x "
         << image.width << endl;
  } else if (choice == 2) {
    // 180° clockwise rotation
    rotatedImage = Image(image.width, image.height);
    for (int i = 0; i < image.width; i++) {
      for (int j = 0; j < image.height; j++) {
        for (int k = 0; k < image.channels; k++) {
          // (i,j) -> (width-1-i, height-1-j)
          rotatedImage(image.width - 1 - i, image.height - 1 - j, k) =
              image(i, j, k);
        }
      }
    }
    cout << "Image rotated 180° clockwise! Size remains: " << image.width
         << " x " << image.height << endl;
  } else if (choice == 3) {
    // 270° clockwise rotation (90° counter-clockwise)
    rotatedImage = Image(image.height, image.width);
    for (int i = 0; i < image.width; i++) {
      for (int j = 0; j < image.height; j++) {
        for (int k = 0; k < image.channels; k++) {
          // (i,j) -> (height-1-j, i)
          rotatedImage(image.height - 1 - j, i, k) = image(i, j, k);
        }
      }
    }
    cout << "Image rotated 270° clockwise! New size: " << image.height << " x "
         << image.width << endl;
  } else {
    cout << "Invalid choice! No rotation applied.\n";
    return 1;
  }

  cout << "Pls enter image name to store rotated image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";

  cin >> filename;
  rotatedImage.saveImage(filename);

  cout << "Rotation completed successfully!\n";
  return 0;
}
