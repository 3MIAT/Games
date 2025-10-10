// A demo for detecting image edges using Sobel edge detection

#include <cmath>
#include <iostream>
using namespace std;
#include "library/Image_Class.h"

int main() {
  string filename;
  cout << "Pls enter image name to detect edges: ";
  cin >> filename;

  Image image(filename);

  cout << "Original image dimensions: " << image.width << " x " << image.height
       << endl;

  // Create edge-detected image
  Image edgeImage(image.width, image.height);

  // First, convert to grayscale
  Image grayImage(image.width, image.height);
  for (int i = 0; i < image.width; i++) {
    for (int j = 0; j < image.height; j++) {
      int gray = (image(i, j, 0) + image(i, j, 1) + image(i, j, 2)) / 3;
      grayImage(i, j, 0) = gray;
      grayImage(i, j, 1) = gray;
      grayImage(i, j, 2) = gray;
    }
  }

  // Apply Gaussian blur to reduce noise
  Image blurredImage(image.width, image.height);
  int gaussian[5][5] = {{1, 4, 6, 4, 1},
                        {4, 16, 24, 16, 4},
                        {6, 24, 36, 24, 6},
                        {4, 16, 24, 16, 4},
                        {1, 4, 6, 4, 1}};

  for (int i = 2; i < image.width - 2; i++) {
    for (int j = 2; j < image.height - 2; j++) {
      int sum = 0;
      for (int ki = -2; ki <= 2; ki++) {
        for (int kj = -2; kj <= 2; kj++) {
          sum += grayImage(i + ki, j + kj, 0) * gaussian[ki + 2][kj + 2];
        }
      }
      int blurred = sum / 256; // Normalize
      blurredImage(i, j, 0) = blurred;
      blurredImage(i, j, 1) = blurred;
      blurredImage(i, j, 2) = blurred;
    }
  }

  // Sobel edge detection kernels
  int sobelX[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
  int sobelY[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

  for (int i = 1; i < image.width - 1; i++) {
    for (int j = 1; j < image.height - 1; j++) {
      int gx = 0, gy = 0;

      // Apply Sobel kernels to blurred image
      for (int ki = -1; ki <= 1; ki++) {
        for (int kj = -1; kj <= 1; kj++) {
          int gray = blurredImage(i + ki, j + kj, 0);
          gx += gray * sobelX[ki + 1][kj + 1];
          gy += gray * sobelY[ki + 1][kj + 1];
        }
      }

      // Calculate gradient magnitude
      int magnitude = sqrt(gx * gx + gy * gy);

      // Use higher threshold for cleaner edges
      if (magnitude > 50) {
        edgeImage(i, j, 0) = 0; // Black edge
        edgeImage(i, j, 1) = 0;
        edgeImage(i, j, 2) = 0;
      } else {
        edgeImage(i, j, 0) = 255; // White background
        edgeImage(i, j, 1) = 255;
        edgeImage(i, j, 2) = 255;
      }
    }
  }

  // Handle border pixels (set to white background)
  for (int i = 0; i < image.width; i++) {
    edgeImage(i, 0, 0) = 255;
    edgeImage(i, 0, 1) = 255;
    edgeImage(i, 0, 2) = 255;
    edgeImage(i, image.height - 1, 0) = 255;
    edgeImage(i, image.height - 1, 1) = 255;
    edgeImage(i, image.height - 1, 2) = 255;
  }

  for (int j = 0; j < image.height; j++) {
    edgeImage(0, j, 0) = 255;
    edgeImage(0, j, 1) = 255;
    edgeImage(0, j, 2) = 255;
    edgeImage(image.width - 1, j, 0) = 255;
    edgeImage(image.width - 1, j, 1) = 255;
    edgeImage(image.width - 1, j, 2) = 255;
  }

  cout << "Edge detection completed!" << endl;
  cout << "Edges are highlighted as black lines on white background." << endl;

  cout << "Pls enter image name to store edge-detected image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";

  cin >> filename;
  edgeImage.saveImage(filename);

  cout << "Edge detection filter applied successfully!\n";
  return 0;
}
