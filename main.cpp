#include <iostream>
#include "Image_Class.h";
#include "Invert.h"
#include "BlackAndWhite.h"
#include "GrayScale.h"


using namespace std;

int main() {
	Image image;
	bool imageLoaded = false;
	int choice;



	fo(;;)
	{

		cout << "\n================  Baby Photoshop  ================\n" << endl;
		cout << "1. Upload (load) Image\n";
		cout << "2. Grayscale\n";
		cout << "3. Invert color\n";
		cout << "4. Black & White\n";
		cout << "5. Flip\n";
		cout << "6. Rotate\n";
		cout << "7. Merge\n";
		cout << "8. Save Image\n";
		cout << "9. Exit\n\n";
		cout << "Choose an Option: ";
		cin >> choice;

		if (choice == 1)
		{
			string fileName;
			cout << "Enter image file's name (with Extension): ";
			cin >> fileName;
			image.loadNewImage(fileName);
			imageLoaded = true;
			cout<<"Image Loaded Successfully! ^_^\n"
		}
		else if (choice == 2)
		{
			if (!imageLoaded)
			{
				cout << "Please upload an image first!\n";
				continue;
			}
			GrayScale(Image);
			cout << "GrayScale filter applied.\n";
		}
		else if (choice == 3)
		{
			if (!imageLoaded)
			{
				cout << "Please upload an image first!\n";
				continue;
			}
			Invert(Image);
			cout << "Invert filter applied.\n";
		}
		else if (choice == 4)
		{
			if (!imageLoaded)
			{
				cout << "Please upload an image first!\n";
				continue;
			}
			BlackAndWhite(Image);
			cout << " Black & White filter applied.\n";
		}
		else if (choice == 5)
		{

		}
		else if (choice == 6)
		{

		}
		else if (choice == 7)
		{

		}
		else if (choice == 8)
		{
			if (!imageLoaded)
			{
				cout << "No image to save!\n";
				continue;
			}
			string outputFile;
			cout << "Enter the new image's Name (.png, .jpng, .jpg): ";
			cin >> outputFile;
			Image.saveImage(outputFile)
				cout << "Image saved as " << outputFile << "Successfully!" << endl;
		}
		else if (choice == 9)
		{
			char saveChoice;
			cout << "Do you want to save bafore exit? (y/n): ";
			cin >> saveChoice;
			if (saveChoice == 'y' || saveChoice == 'Y')
			{
				string outputFile;
				cout << "Enter the new image's Name (.png, .jpng, .jpg): ";
				cin >> outputFile;
				Image.saveImage(outputFile)
			    cout << "Image saved" << endl;
			}
			cout << "thanks for using our program, bye...\n" << endl;
		}
		else
		{
			cout << "Invalid Choice. Try Again.\n" << endl;
			continue;
		}

	}
		

	return 0;
}