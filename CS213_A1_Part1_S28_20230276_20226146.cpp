// assignment 1 part 1
// amr yasser salah ibrahim : 20230276 did filters 4,5,6
// Mahmoud Magdy teama : 20226146 did filters 1,2,3

#include <iostream>
using namespace std;
#include "library/Image_Class.h"

void grayscaleFilter();
void blackWhiteFilter();
void invertFilter();
void flipFilter();
void mergeFilter();
void rotateFilter();

int main() {
  int choice;

  cout << "=== Image Processing Filters ===" << endl;
  cout << "Welcome to the Image Processing System!" << endl;

  do {
    cout << "\nChoose a filter to apply:" << endl;
    cout << "1. Grayscale Filter" << endl;
    cout << "2. Black & White Filter" << endl;
    cout << "3. Invert Colors Filter" << endl;
    cout << "4. Flip Image Filter" << endl;
    cout << "5. Merge Images Filter" << endl;
    cout << "6. Rotate Image Filter" << endl;
    cout << "0. Exit Program" << endl;
    cout << "Enter your choice (0-6): ";
    cin >> choice;

    switch (choice) {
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
    case 0:
      cout << "Thank you for using Image Processing System! Goodbye!" << endl;
      break;
    default:
      cout << "Invalid choice! Please enter a number between 0-6." << endl;
    }
  } while (choice != 0);

  return 0;
}

void grayscaleFilter() {
  string filename;
  cout << "\n=== Grayscale Filter ===" << endl;
  cout << "Pls enter colored image name to turn to gray scale: ";
  cin >> filename;

  Image image(filename);

  for (int i = 0; i < image.width; i++) {
    for (int j = 0; j < image.height; j++) {
      int sum = 0;
      for (int k = 0; k < image.channels; k++) {
        sum += image(i, j, k);
      }
      unsigned char avg = sum / image.channels;
      for (int k = 0; k < image.channels; k++) {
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

void blackWhiteFilter() {
  string filename;
  cout << "\n=== Black & White Filter ===" << endl;
  cout << "Pls enter colored image name to turn to black and white: ";
  cin >> filename;

  Image image(filename);

  for (int i = 0; i < image.width; i++) {
    for (int j = 0; j < image.height; j++) {
      int sum = 0;
      for (int k = 0; k < image.channels; k++) {
        sum += image(i, j, k);
      }
      int avg = sum / image.channels;

      unsigned char color;
      if (avg >= 128) {
        color = 255; // White
      } else {
        color = 0; // Black
      }
      for (int k = 0; k < image.channels; k++) {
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

void invertFilter() {
  string filename;
  cout << "\n=== Invert Colors Filter ===" << endl;
  cout << "Pls enter image name to invert colors: ";
  cin >> filename;

  Image image(filename);

  for (int i = 0; i < image.width; i++) {
    for (int j = 0; j < image.height; j++) {
      for (int k = 0; k < image.channels; k++) {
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

void flipFilter() {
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

  if (choice == 1) {
    for (int i = 0; i < image.width / 2; i++) {
      for (int j = 0; j < image.height; j++) {
        for (int k = 0; k < image.channels; k++) {
          unsigned char temp = image(i, j, k);
          image(i, j, k) = image(image.width - 1 - i, j, k);
          image(image.width - 1 - i, j, k) = temp;
        }
      }
    }
    cout << "Image flipped horizontally!" << endl;
  } else if (choice == 2) {
    for (int i = 0; i < image.width; i++) {
      for (int j = 0; j < image.height / 2; j++) {
        for (int k = 0; k < image.channels; k++) {
          unsigned char temp = image(i, j, k);
          image(i, j, k) = image(i, image.height - 1 - j, k);
          image(i, image.height - 1 - j, k) = temp;
        }
      }
    }
    cout << "Image flipped vertically!" << endl;
  } else {
    cout << "Invalid choice! No flip applied." << endl;
    return;
  }

  cout << "Pls enter image name to store new image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";
  cin >> filename;
  image.saveImage(filename);
  cout << "Flip filter applied successfully!" << endl;
}

void mergeFilter() {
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

  if (choice == 1) {
    int maxWidth = max(image1.width, image2.width);
    int maxHeight = max(image1.height, image2.height);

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

    mergedImage = Image(maxWidth, maxHeight);
    for (int i = 0; i < maxWidth; i++) {
      for (int j = 0; j < maxHeight; j++) {
        for (int k = 0; k < image1.channels; k++) {
          mergedImage(i, j, k) = (image1(i, j, k) + image2(i, j, k)) / 2;
        }
      }
    }
    cout << "Images resized and merged! Final size: " << maxWidth << " x "
         << maxHeight << endl;
  } else if (choice == 2) {
    int minWidth = min(image1.width, image2.width);
    int minHeight = min(image1.height, image2.height);

    mergedImage = Image(minWidth, minHeight);
    for (int i = 0; i < minWidth; i++) {
      for (int j = 0; j < minHeight; j++) {
        for (int k = 0; k < image1.channels; k++) {
          mergedImage(i, j, k) = (image1(i, j, k) + image2(i, j, k)) / 2;
        }
      }
    }
    cout << "Images merged using common area! Final size: " << minWidth << " x "
         << minHeight << endl;
  } else {
    cout << "Invalid choice! No merge applied." << endl;
    return;
  }

  cout << "Pls enter image name to store merged image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";
  cin >> filename1;
  mergedImage.saveImage(filename1);
  cout << "Merge filter applied successfully!" << endl;
}

void rotateFilter() {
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

  if (choice == 1) {
    rotatedImage = Image(image.height, image.width);
    for (int i = 0; i < image.width; i++) {
      for (int j = 0; j < image.height; j++) {
        for (int k = 0; k < image.channels; k++) {
          rotatedImage(j, image.width - 1 - i, k) = image(i, j, k);
        }
      }
    }
    cout << "Image rotated 90° clockwise! New size: " << image.height << " x "
         << image.width << endl;
  } else if (choice == 2) {
    rotatedImage = Image(image.width, image.height);
    for (int i = 0; i < image.width; i++) {
      for (int j = 0; j < image.height; j++) {
        for (int k = 0; k < image.channels; k++) {
          rotatedImage(image.width - 1 - i, image.height - 1 - j, k) =
              image(i, j, k);
        }
      }
    }
    cout << "Image rotated 180° clockwise! Size remains: " << image.width
         << " x " << image.height << endl;
  } else if (choice == 3) {
    rotatedImage = Image(image.height, image.width);
    for (int i = 0; i < image.width; i++) {
      for (int j = 0; j < image.height; j++) {
        for (int k = 0; k < image.channels; k++) {
          rotatedImage(image.height - 1 - j, i, k) = image(i, j, k);
        }
      }
    }
    cout << "Image rotated 270° clockwise! New size: " << image.height << " x "
         << image.width << endl;
  } else {
    cout << "Invalid choice! No rotation applied." << endl;
    return;
  }

  cout << "Pls enter image name to store rotated image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";
  cin >> filename;
  rotatedImage.saveImage(filename);
  cout << "Rotate filter applied successfully!" << endl;
}
