// A demo for inverting image colors (photographic negative effect)

#include <iostream>
using namespace std;
#include "library/Image_Class.h"

int main() {
  string filename;
  cout << "Pls enter image name to invert colors: ";
  cin >> filename;

  Image image(filename);

  for (int i = 0; i < image.width; i++) {
    for (int j = 0; j < image.height; j++) {
      for (int k = 0; k < image.channels; k++) {
        // Invert each RGB channel: 255 - current_value
        image(i, j, k) = 255 - image(i, j, k);
      }
    }
  }

  cout << "Pls enter image name to store new image\n";
  cout << "and specify extension .jpg, .bmp, .png, .tga: ";

  cin >> filename;
  image.saveImage(filename);

  return 0;
}
