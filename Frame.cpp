// A demo for adding frames to images (simple and decorative)

#include <iostream>
using namespace std;
#include "library/Image_Class.h"

int main() {
  string filename;
  cout << "Pls enter image name to add frame: ";
  cin >> filename;

  Image image(filename);

  cout << "Original image dimensions: " << image.width << " x " << image.height
       << endl;

  int frameWidth;

  cout << "Enter frame width in pixels (10-50): ";
  cin >> frameWidth;

  // Validate frame width
  if (frameWidth < 10 || frameWidth > 50) {
    cout << "Invalid frame width! Using default width of 20 pixels." << endl;
    frameWidth = 20;
  }

  // Create framed image with extra space for frame
  Image framedImage(image.width + 2 * frameWidth,
                    image.height + 2 * frameWidth);

  // Copy original image to center of framed image
  for (int i = 0; i < image.width; i++) {
    for (int j = 0; j < image.height; j++) {
      for (int k = 0; k < image.channels; k++) {
        framedImage(i + frameWidth, j + frameWidth, k) = image(i, j, k);
      }
    }
  }

  // Define frame color (blue only)
  unsigned char frameR = 0, frameG = 0, frameB = 255;

  // Simple frame
  for (int i = 0; i < framedImage.width; i++) {
    for (int j = 0; j < framedImage.height; j++) {
      // Check if pixel is in frame area
      if (i < frameWidth || i >= framedImage.width - frameWidth ||
          j < frameWidth || j >= framedImage.height - frameWidth) {
        framedImage(i, j, 0) = frameR;
        framedImage(i, j, 1) = frameG;
        framedImage(i, j, 2) = frameB;
      }
    }
  }
  cout << "Simple frame added!" << endl;

  cout << "Frame width: " << frameWidth << " pixels" << endl;
  cout << "New image dimensions: " << framedImage.width << " x "
       << framedImage.height << endl;

  cout << "Pls enter image name to store framed image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";

  cin >> filename;
  framedImage.saveImage(filename);

  cout << "Frame filter applied successfully!\n";
  return 0;
}
