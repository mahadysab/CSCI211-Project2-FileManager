#include "ImageFile.h"

// Default constructor
ImageFile::ImageFile() : File("", "gif")
{
    rows = 0;
    cols = 0;
    colorDepth = 0;
}

// Constructor
ImageFile::ImageFile(string n, int r, int c, int depth) : File(n, "gif")
{
    rows = r;
    cols = c;
    colorDepth = depth;
}

// Return rows
int ImageFile::getRows() const
{
    return rows;
}

// Return columns
int ImageFile::getCols() const
{
    return cols;
}

// Return color depth
int ImageFile::getColorDepth() const
{
    return colorDepth;
}

// Image size formula
// size = (rows * cols * colorDepth) / 8
int ImageFile::getSize() const
{
    int pixels = rows * cols;
    int bits = pixels * colorDepth;

    return bits / 8;
}

// Display image file properties
void ImageFile::display() const
{
    cout << "File Name: " << name << "." << type << endl; 
    cout << "Type: " << type << endl;
    cout << "Rows: " << rows << endl;
    cout << "Columns: " << cols << endl;
    cout << "Color Depth: " << colorDepth << " bits" << endl;
    cout << "Size (bytes): " << getSize() << endl;
}