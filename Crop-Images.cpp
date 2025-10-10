// A demo for cropping images by specifying starting point and dimensions

#include <iostream>
using namespace std;
#include "library/Image_Class.h"

int main() {
  string filename;
  cout << "Pls enter image name to crop: ";
  cin >> filename;

  Image image(filename);

  cout << "Original image dimensions: " << image.width << " x " << image.height
       << endl;

  int x, y, width, height;
  cout << "Enter the starting point (upper left corner):" << endl;
  cout << "X coordinate (0 to " << image.width - 1 << "): ";
  cin >> x;
  cout << "Y coordinate (0 to " << image.height - 1 << "): ";
  cin >> y;

  cout << "Enter the dimensions of the area to crop:" << endl;
  cout << "Width (1 to " << image.width - x << "): ";
  cin >> width;
  cout << "Height (1 to " << image.height - y << "): ";
  cin >> height;

  // Validate input
  if (x < 0 || y < 0 || x >= image.width || y >= image.height) {
    cout << "Error: Starting point is outside image boundaries!" << endl;
    return 1;
  }

  if (width <= 0 || height <= 0) {
    cout << "Error: Width and height must be positive!" << endl;
    return 1;
  }

  if (x + width > image.width || y + height > image.height) {
    cout << "Error: Crop area extends beyond image boundaries!" << endl;
    cout << "Maximum width from x=" << x << ": " << image.width - x << endl;
    cout << "Maximum height from y=" << y << ": " << image.height - y << endl;
    return 1;
  }

  // Create cropped image
  Image croppedImage(width, height);

  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      for (int k = 0; k < image.channels; k++) {
        // Copy pixel from original image to cropped image
        croppedImage(i, j, k) = image(x + i, y + j, k);
      }
    }
  }

  cout << "Crop area: " << width << " x " << height << " pixels" << endl;
  cout << "Starting from position (" << x << ", " << y << ")" << endl;
  cout << "Cropped image created successfully!" << endl;

  cout << "Pls enter image name to store cropped image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";

  cin >> filename;
  croppedImage.saveImage(filename);

  cout << "Crop filter applied successfully!\n";
  return 0;
}
