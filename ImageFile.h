#ifndef IMAGEFILE_H
#define IMAGEFILE_H

#include "File.h"

// ImageFile is derived from File
class ImageFile : public File
{
private:
    int rows;        // pixel rows
    int cols;        // pixel columns
    int colorDepth;  // bits per pixel

public:

    ImageFile();

    ImageFile(string name, int r, int c, int depth);

    int getRows() const;
    int getCols() const;
    int getColorDepth() const;

    // Calculate image size
    int getSize() const;

    // Display image file information
    void display() const;
};

#endif