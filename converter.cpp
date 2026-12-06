#define STB_IMAGE_IMPLEMENTATION
#include "include/stb_image.h"

#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

using namespace std;

// Characters used for brightness mapping
const string ASCII_CHARS = " .:-=+*#%@";

// Convert an image into ASCII art
void convertToASCII(string imagePath, string outputPath)
{
    int width, height, channels;

    // Load image
    unsigned char* image = stbi_load(
        imagePath.c_str(),
        &width,
        &height,
        &channels,
        3
    );

    // Check if image loaded successfully
    if (image == nullptr)
    {
        cout << "Error: Could not load image!\n";
        return;
    }
    cout << "Original width: " << width << endl;
    cout << "Original height: " << height << endl;


    cout << "\nImage loaded successfully!\n";
    cout << "Width: " << width << endl;
    cout << "Height: " << height << endl;

    
    // Set maximum ASCII dimensions
    int maxWidth = 100;
    int maxHeight = 20;

// Correct for terminal character proportions
double aspectCorrection = 2.2;

double scaleWidth = (double)maxWidth / width;
double scaleHeight = (double)(maxHeight * aspectCorrection) / height;

double scale = min(scaleWidth, scaleHeight);

int newWidth = max(1, (int)(width * scale));
int newHeight = max(1, (int)(height * scale / aspectCorrection));

    cout << "ASCII width: " << newWidth << endl;
    cout << "ASCII height: " << newHeight << endl;


    /* Correct for terminal character proportions
    int newHeight = (height * newWidth) / width / 2;*/

    // Open output file
    ofstream outputFile(outputPath);

    if (!outputFile)
    {
        cout << "Error: Could not create output file!\n";
        stbi_image_free(image);
        return;
    }

    // Process image row by row
    for (int y = 0; y < newHeight; y++)
    {
        for (int x = 0; x < newWidth; x++)
        {
            // Find corresponding original pixel
            int originalX = x * width / newWidth;
            int originalY = y * height / newHeight;

            int pixelIndex =
                (originalY * width + originalX) * 3;

            // Get RGB values
            int red = image[pixelIndex];
            int green = image[pixelIndex + 1];
            int blue = image[pixelIndex + 2];

            // Calculate grayscale brightness
            int brightness =
                0.299 * red +
                0.587 * green +
                0.114 * blue;

            // Map brightness to ASCII character
            int index = brightness * (ASCII_CHARS.length() - 1) / 255;

            outputFile << ASCII_CHARS[index];
        }

        outputFile << '\n';
    }

    outputFile.close();

    // Free image memory
    stbi_image_free(image);

    cout << "ASCII art saved to: " << outputPath << endl;
}


// Main function
int main()
{
    string imagePath;
    string outputPath;

    cout << "================================\n";
    cout << "       SOLARIS ASCII CONVERTER   \n";
    cout << "================================\n";

    char choice;

    do
    {
        cout << "\nEnter image path: ";
        cin >> imagePath;

        cout << "Enter output file name: ";
        cin >> outputPath;

        convertToASCII(imagePath, outputPath);

        cout << "\nConvert another image? (y/n): ";
        cin >> choice;

    } while (choice == 'y' || choice == 'Y');

    cout << "\nConversion complete. Goodbye!\n";

    return 0;
}
