// assignment 1 part 1
// amr yasser salah ibrahim : 20230276 did filters 4,5,6,7,8,9,10,11,12
// Mahmoud Magdy teama : 20226146 did filters 1,2,3

#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;
#include "library/Image_Class.h"

void grayscaleFilter();
void blackWhiteFilter();
void invertFilter();
void flipFilter();
void mergeFilter();
void rotateFilter();
void darkenLightenFilter();
void cropFilter();
void frameFilter();
void edgeDetectionFilter();
void resizeFilter();
void blurFilter();

int main()
{
  int choice;

  cout << "=== Image Processing Filters ===" << endl;
  cout << "Welcome to the Image Processing System!" << endl;

  do
  {
    cout << "\nChoose a filter to apply:" << endl;
    cout << "1. Grayscale Filter" << endl;
    cout << "2. Black & White Filter" << endl;
    cout << "3. Invert Colors Filter" << endl;
    cout << "4. Flip Image Filter" << endl;
    cout << "5. Merge Images Filter" << endl;
    cout << "6. Rotate Image Filter" << endl;
    cout << "7. Darken/Lighten Image Filter" << endl;
    cout << "8. Crop Image Filter" << endl;
    cout << "9. Add Frame Filter" << endl;
    cout << "10. Detect Image Edges Filter" << endl;
    cout << "11. Resize Image Filter" << endl;
    cout << "12. Blur Image Filter" << endl;
    cout << "0. Exit Program" << endl;
    cout << "Enter your choice (0-12): ";
    cin >> choice;

    switch (choice)
    {
    case 1:
      grayscaleFilter();
      break;
    case 2:
      blackWhiteFilter();
      break;
    case 3:
      invertFilter();
      break;
    case 4:
      flipFilter();
      break;
    case 5:
      mergeFilter();
      break;
    case 6:
      rotateFilter();
      break;
    case 7:
      darkenLightenFilter();
      break;
    case 8:
      cropFilter();
      break;
    case 9:
      frameFilter();
      break;
    case 10:
      edgeDetectionFilter();
      break;
    case 11:
      resizeFilter();
      break;
    case 12:
      blurFilter();
      break;
    case 0:
      cout << "Thank you for using Image Processing System! Goodbye!" << endl;
      break;
    default:
      cout << "Invalid choice! Please enter a number between 0-12." << endl;
    }
  } while (choice != 0);

  return 0;
}

void grayscaleFilter()
{
  string filename;
  cout << "\n=== Grayscale Filter ===" << endl;
  cout << "Pls enter colored image name to turn to gray scale: ";
  cin >> filename;

  Image image(filename);

  for (int i = 0; i < image.width; i++)
  {
    for (int j = 0; j < image.height; j++)
    {
      int sum = 0;
      for (int k = 0; k < image.channels; k++)
      {
        sum += image(i, j, k);
      }
      unsigned char avg = sum / image.channels;
      for (int k = 0; k < image.channels; k++)
      {
        image(i, j, k) = avg;
      }
    }
  }

  cout << "Pls enter image name to store new image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";
  cin >> filename;
  image.saveImage(filename);
  cout << "Grayscale filter applied successfully!" << endl;
}

void blackWhiteFilter()
{
  string filename;
  cout << "\n=== Black & White Filter ===" << endl;
  cout << "Pls enter colored image name to turn to black and white: ";
  cin >> filename;

  Image image(filename);

  for (int i = 0; i < image.width; i++)
  {
    for (int j = 0; j < image.height; j++)
    {
      int sum = 0;
      for (int k = 0; k < image.channels; k++)
      {
        sum += image(i, j, k);
      }
      int avg = sum / image.channels;

      unsigned char color;
      if (avg >= 128)
      {
        color = 255; // White
      }
      else
      {
        color = 0; // Black
      }
      for (int k = 0; k < image.channels; k++)
      {
        image(i, j, k) = color;
      }
    }
  }

  cout << "Pls enter image name to store new image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";
  cin >> filename;
  image.saveImage(filename);
  cout << "Black & White filter applied successfully!" << endl;
}

void invertFilter()
{
  string filename;
  cout << "\n=== Invert Colors Filter ===" << endl;
  cout << "Pls enter image name to invert colors: ";
  cin >> filename;

  Image image(filename);

  for (int i = 0; i < image.width; i++)
  {
    for (int j = 0; j < image.height; j++)
    {
      for (int k = 0; k < image.channels; k++)
      {
        image(i, j, k) = 255 - image(i, j, k);
      }
    }
  }

  cout << "Pls enter image name to store new image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";
  cin >> filename;
  image.saveImage(filename);
  cout << "Invert colors filter applied successfully!" << endl;
}

void flipFilter()
{
  string filename;
  cout << "\n=== Flip Image Filter ===" << endl;
  cout << "Pls enter image name to flip: ";
  cin >> filename;

  Image image(filename);

  int choice;
  cout << "Choose flip type:\n";
  cout << "1. Horizontal flip (left-right)\n";
  cout << "2. Vertical flip (top-bottom)\n";
  cout << "Enter your choice (1 or 2): ";
  cin >> choice;

  if (choice == 1)
  {
    for (int i = 0; i < image.width / 2; i++)
    {
      for (int j = 0; j < image.height; j++)
      {
        for (int k = 0; k < image.channels; k++)
        {
          unsigned char temp = image(i, j, k);
          image(i, j, k) = image(image.width - 1 - i, j, k);
          image(image.width - 1 - i, j, k) = temp;
        }
      }
    }
    cout << "Image flipped horizontally!" << endl;
  }
  else if (choice == 2)
  {
    for (int i = 0; i < image.width; i++)
    {
      for (int j = 0; j < image.height / 2; j++)
      {
        for (int k = 0; k < image.channels; k++)
        {
          unsigned char temp = image(i, j, k);
          image(i, j, k) = image(i, image.height - 1 - j, k);
          image(i, image.height - 1 - j, k) = temp;
        }
      }
    }
    cout << "Image flipped vertically!" << endl;
  }
  else
  {
    cout << "Invalid choice! No flip applied." << endl;
    return;
  }

  cout << "Pls enter image name to store new image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";
  cin >> filename;
  image.saveImage(filename);
  cout << "Flip filter applied successfully!" << endl;
}

void mergeFilter()
{
  string filename1, filename2;
  cout << "\n=== Merge Images Filter ===" << endl;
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

  if (choice == 1)
  {
    int maxWidth = max(image1.width, image2.width);
    int maxHeight = max(image1.height, image2.height);

    if (image1.width != maxWidth || image1.height != maxHeight)
    {
      Image resized1(maxWidth, maxHeight);
      for (int i = 0; i < maxWidth; i++)
      {
        for (int j = 0; j < maxHeight; j++)
        {
          int origI = (i * image1.width) / maxWidth;
          int origJ = (j * image1.height) / maxHeight;
          for (int k = 0; k < image1.channels; k++)
          {
            resized1(i, j, k) = image1(origI, origJ, k);
          }
        }
      }
      image1 = resized1;
    }

    if (image2.width != maxWidth || image2.height != maxHeight)
    {
      Image resized2(maxWidth, maxHeight);
      for (int i = 0; i < maxWidth; i++)
      {
        for (int j = 0; j < maxHeight; j++)
        {
          int origI = (i * image2.width) / maxWidth;
          int origJ = (j * image2.height) / maxHeight;
          for (int k = 0; k < image2.channels; k++)
          {
            resized2(i, j, k) = image2(origI, origJ, k);
          }
        }
      }
      image2 = resized2;
    }

    mergedImage = Image(maxWidth, maxHeight);
    for (int i = 0; i < maxWidth; i++)
    {
      for (int j = 0; j < maxHeight; j++)
      {
        for (int k = 0; k < image1.channels; k++)
        {
          mergedImage(i, j, k) = (image1(i, j, k) + image2(i, j, k)) / 2;
        }
      }
    }
    cout << "Images resized and merged! Final size: " << maxWidth << " x "
         << maxHeight << endl;
  }
  else if (choice == 2)
  {
    int minWidth = min(image1.width, image2.width);
    int minHeight = min(image1.height, image2.height);

    mergedImage = Image(minWidth, minHeight);
    for (int i = 0; i < minWidth; i++)
    {
      for (int j = 0; j < minHeight; j++)
      {
        for (int k = 0; k < image1.channels; k++)
        {
          mergedImage(i, j, k) = (image1(i, j, k) + image2(i, j, k)) / 2;
        }
      }
    }
    cout << "Images merged using common area! Final size: " << minWidth << " x "
         << minHeight << endl;
  }
  else
  {
    cout << "Invalid choice! No merge applied." << endl;
    return;
  }

  cout << "Pls enter image name to store merged image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";
  cin >> filename1;
  mergedImage.saveImage(filename1);
  cout << "Merge filter applied successfully!" << endl;
}

void rotateFilter()
{
  string filename;
  cout << "\n=== Rotate Image Filter ===" << endl;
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

  if (choice == 1)
  {
    rotatedImage = Image(image.height, image.width);
    for (int i = 0; i < image.width; i++)
    {
      for (int j = 0; j < image.height; j++)
      {
        for (int k = 0; k < image.channels; k++)
        {
          rotatedImage(j, image.width - 1 - i, k) = image(i, j, k);
        }
      }
    }
    cout << "Image rotated 90° clockwise! New size: " << image.height << " x "
         << image.width << endl;
  }
  else if (choice == 2)
  {
    rotatedImage = Image(image.width, image.height);
    for (int i = 0; i < image.width; i++)
    {
      for (int j = 0; j < image.height; j++)
      {
        for (int k = 0; k < image.channels; k++)
        {
          rotatedImage(image.width - 1 - i, image.height - 1 - j, k) =
              image(i, j, k);
        }
      }
    }
    cout << "Image rotated 180° clockwise! Size remains: " << image.width
         << " x " << image.height << endl;
  }
  else if (choice == 3)
  {
    rotatedImage = Image(image.height, image.width);
    for (int i = 0; i < image.width; i++)
    {
      for (int j = 0; j < image.height; j++)
      {
        for (int k = 0; k < image.channels; k++)
        {
          rotatedImage(image.height - 1 - j, i, k) = image(i, j, k);
        }
      }
    }
    cout << "Image rotated 270° clockwise! New size: " << image.height << " x "
         << image.width << endl;
  }
  else
  {
    cout << "Invalid choice! No rotation applied." << endl;
    return;
  }

  cout << "Pls enter image name to store rotated image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";
  cin >> filename;
  rotatedImage.saveImage(filename);
  cout << "Rotate filter applied successfully!" << endl;
}

void darkenLightenFilter()
{
  string filename;
  cout << "\n=== Darken/Lighten Image Filter ===" << endl;
  cout << "Pls enter image name to darken or lighten: ";
  cin >> filename;

  Image image(filename);

  int choice;
  cout << "Choose adjustment type:\n";
  cout << "1. Darken image by 50%\n";
  cout << "2. Lighten image by 50%\n";
  cout << "Enter your choice (1 or 2): ";
  cin >> choice;

  if (choice == 1)
  {
    // Darken image by 50%
    for (int i = 0; i < image.width; i++)
    {
      for (int j = 0; j < image.height; j++)
      {
        for (int k = 0; k < image.channels; k++)
        {
          // Reduce pixel value by 50%
          image(i, j, k) = image(i, j, k) * 0.5;
        }
      }
    }
    cout << "Image darkened by 50%!" << endl;
  }
  else if (choice == 2)
  {
    // Lighten image by 50%
    for (int i = 0; i < image.width; i++)
    {
      for (int j = 0; j < image.height; j++)
      {
        for (int k = 0; k < image.channels; k++)
        {
          // Increase pixel value by 50% (but cap at 255)
          int newValue = image(i, j, k) * 1.5;
          if (newValue > 255)
          {
            newValue = 255;
          }
          image(i, j, k) = newValue;
        }
      }
    }
    cout << "Image lightened by 50%!" << endl;
  }
  else
  {
    cout << "Invalid choice! No adjustment applied." << endl;
    return;
  }

  cout << "Pls enter image name to store adjusted image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";
  cin >> filename;
  image.saveImage(filename);
  cout << "Darken/Lighten filter applied successfully!" << endl;
}

void cropFilter()
{
  string filename;
  cout << "\n=== Crop Image Filter ===" << endl;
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
  if (x < 0 || y < 0 || x >= image.width || y >= image.height)
  {
    cout << "Error: Starting point is outside image boundaries!" << endl;
    return;
  }

  if (width <= 0 || height <= 0)
  {
    cout << "Error: Width and height must be positive!" << endl;
    return;
  }

  if (x + width > image.width || y + height > image.height)
  {
    cout << "Error: Crop area extends beyond image boundaries!" << endl;
    cout << "Maximum width from x=" << x << ": " << image.width - x << endl;
    cout << "Maximum height from y=" << y << ": " << image.height - y << endl;
    return;
  }

  // Create cropped image
  Image croppedImage(width, height);

  for (int i = 0; i < width; i++)
  {
    for (int j = 0; j < height; j++)
    {
      for (int k = 0; k < image.channels; k++)
      {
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
  cout << "Crop filter applied successfully!" << endl;
}

void frameFilter()
{
  string filename;
  cout << "\n=== Add Frame Filter ===" << endl;
  cout << "Pls enter image name to add frame: ";
  cin >> filename;

  Image image(filename);

  cout << "Original image dimensions: " << image.width << " x " << image.height
       << endl;

  int frameWidth;
  cout << "Enter frame width in pixels (10-50): ";
  cin >> frameWidth;

  // Validate frame width
  if (frameWidth < 10 || frameWidth > 50)
  {
    cout << "Invalid frame width! Using default width of 20 pixels." << endl;
    frameWidth = 20;
  }

  // Create framed image with extra space for frame
  Image framedImage(image.width + 2 * frameWidth,
                    image.height + 2 * frameWidth);

  // Copy original image to center of framed image
  for (int i = 0; i < image.width; i++)
  {
    for (int j = 0; j < image.height; j++)
    {
      for (int k = 0; k < image.channels; k++)
      {
        framedImage(i + frameWidth, j + frameWidth, k) = image(i, j, k);
      }
    }
  }

  // Define frame color (blue only)
  unsigned char frameR = 0, frameG = 0, frameB = 255;

  // Simple frame
  for (int i = 0; i < framedImage.width; i++)
  {
    for (int j = 0; j < framedImage.height; j++)
    {
      // Check if pixel is in frame area
      if (i < frameWidth || i >= framedImage.width - frameWidth ||
          j < frameWidth || j >= framedImage.height - frameWidth)
      {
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
  cout << "Frame filter applied successfully!" << endl;
}

void edgeDetectionFilter()
{
  string filename;
  cout << "\n=== Detect Image Edges Filter ===" << endl;
  cout << "Pls enter image name to detect edges: ";
  cin >> filename;

  Image image(filename);

  cout << "Original image dimensions: " << image.width << " x " << image.height
       << endl;

  // Create edge-detected image
  Image edgeImage(image.width, image.height);

  // First, convert to grayscale
  Image grayImage(image.width, image.height);
  for (int i = 0; i < image.width; i++)
  {
    for (int j = 0; j < image.height; j++)
    {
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

  for (int i = 2; i < image.width - 2; i++)
  {
    for (int j = 2; j < image.height - 2; j++)
    {
      int sum = 0;
      for (int ki = -2; ki <= 2; ki++)
      {
        for (int kj = -2; kj <= 2; kj++)
        {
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

  for (int i = 1; i < image.width - 1; i++)
  {
    for (int j = 1; j < image.height - 1; j++)
    {
      int gx = 0, gy = 0;

      // Apply Sobel kernels to blurred image
      for (int ki = -1; ki <= 1; ki++)
      {
        for (int kj = -1; kj <= 1; kj++)
        {
          int gray = blurredImage(i + ki, j + kj, 0);
          gx += gray * sobelX[ki + 1][kj + 1];
          gy += gray * sobelY[ki + 1][kj + 1];
        }
      }

      // Calculate gradient magnitude
      int magnitude = sqrt(gx * gx + gy * gy);

      // Use higher threshold for cleaner edges
      if (magnitude > 50)
      {
        edgeImage(i, j, 0) = 0; // Black edge
        edgeImage(i, j, 1) = 0;
        edgeImage(i, j, 2) = 0;
      }
      else
      {
        edgeImage(i, j, 0) = 255; // White background
        edgeImage(i, j, 1) = 255;
        edgeImage(i, j, 2) = 255;
      }
    }
  }

  // Handle border pixels (set to white background)
  for (int i = 0; i < image.width; i++)
  {
    edgeImage(i, 0, 0) = 255;
    edgeImage(i, 0, 1) = 255;
    edgeImage(i, 0, 2) = 255;
    edgeImage(i, image.height - 1, 0) = 255;
    edgeImage(i, image.height - 1, 1) = 255;
    edgeImage(i, image.height - 1, 2) = 255;
  }

  for (int j = 0; j < image.height; j++)
  {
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
  cout << "Edge detection filter applied successfully!" << endl;
}

void resizeFilter()
{
  string filename;
  cout << "\n=== Resize Image Filter ===" << endl;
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
  if (newWidth <= 0 || newHeight <= 0)
  {
    cout << "Error: Width and height must be positive!" << endl;
    return;
  }

  if (newWidth > 5000 || newHeight > 5000)
  {
    cout << "Error: Dimensions too large! Maximum allowed: 5000x5000" << endl;
    return;
  }

  // Create resized image
  Image resizedImage(newWidth, newHeight);

  // Resize using bilinear interpolation to maintain image details
  for (int i = 0; i < newWidth; i++)
  {
    for (int j = 0; j < newHeight; j++)
    {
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
      for (int k = 0; k < image.channels; k++)
      {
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
  cout << "Resize filter applied successfully!" << endl;
}

void blurFilter()
{
  string filename;
  cout << "\n=== Blur Image Filter ===" << endl;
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

  for (int i = halfKernel; i < image.width - halfKernel; i++)
  {
    for (int j = halfKernel; j < image.height - halfKernel; j++)
    {
      for (int k = 0; k < image.channels; k++)
      {
        int sum = 0;
        int count = 0;

        // Apply blur kernel
        for (int ki = -halfKernel; ki <= halfKernel; ki++)
        {
          for (int kj = -halfKernel; kj <= halfKernel; kj++)
          {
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
  for (int i = 0; i < image.width; i++)
  {
    for (int j = 0; j < image.height; j++)
    {
      if (i < halfKernel || i >= image.width - halfKernel || j < halfKernel ||
          j >= image.height - halfKernel)
      {
        for (int k = 0; k < image.channels; k++)
        {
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
  cout << "Blur filter applied successfully!" << endl;
}
