// A demo for resizing images while maintaining image details

#include <iostream>
using namespace std;
#include "library/Image_Class.h"

int main() {
  string filename;
  cout << "Pls enter image name to resize: ";
  cin >> filename;

  Image image(filename);

  cout << "Original image dimensions: " << image.width << " x " << image.height
       << endl;

  int newWidth, newHeight;
  cout << "Enter new width: ";
  cin >> newWidth;
  cout << "Enter new height: ";
  cin >> newHeight;

  // Validate input dimensions
  if (newWidth <= 0 || newHeight <= 0) {
    cout << "Error: Width and height must be positive!" << endl;
    return 1;
  }

  if (newWidth > 5000 || newHeight > 5000) {
    cout << "Error: Dimensions too large! Maximum allowed: 5000x5000" << endl;
    return 1;
  }

  // Create resized image
  Image resizedImage(newWidth, newHeight);

  // Resize using bilinear interpolation to maintain image details
  for (int i = 0; i < newWidth; i++) {
    for (int j = 0; j < newHeight; j++) {
      // Calculate corresponding position in original image
      float x = (float)i * image.width / newWidth;
      float y = (float)j * image.height / newHeight;

      // Get integer coordinates for interpolation
      int x1 = (int)x;
      int y1 = (int)y;
      int x2 = min(x1 + 1, image.width - 1);
      int y2 = min(y1 + 1, image.height - 1);

      // Calculate fractional parts
      float fx = x - x1;
      float fy = y - y1;

      // Bilinear interpolation for each channel
      for (int k = 0; k < image.channels; k++) {
        // Get four corner values
        int v1 = image(x1, y1, k); // Top-left
        int v2 = image(x2, y1, k); // Top-right
        int v3 = image(x1, y2, k); // Bottom-left
        int v4 = image(x2, y2, k); // Bottom-right

        // Interpolate horizontally
        int top = v1 + fx * (v2 - v1);
        int bottom = v3 + fx * (v4 - v3);

        // Interpolate vertically
        int result = top + fy * (bottom - top);

        // Ensure result is within valid range
        if (result < 0)
          result = 0;
        if (result > 255)
          result = 255;

        resizedImage(i, j, k) = result;
      }
    }
  }

  cout << "Image resized successfully!" << endl;
  cout << "Original size: " << image.width << " x " << image.height << endl;
  cout << "New size: " << newWidth << " x " << newHeight << endl;

  cout << "Pls enter image name to store resized image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";

  cin >> filename;
  resizedImage.saveImage(filename);

  cout << "Resize filter applied successfully!\n";
  return 0;
}
