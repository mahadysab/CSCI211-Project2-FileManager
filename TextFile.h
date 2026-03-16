#ifndef TEXTFILE_H
#define TEXTFILE_H

#include "File.h"

// TextFile is derived from File
class TextFile : public File
{
private:
    int charCount; // number of ASCII characters in the file

public:

    // Default constructor
    TextFile();

    // Constructor with parameters
    TextFile(string name, int count);

    // Return number of characters
    int getCharCount() const;

    // Returns file size in bytes
    int getSize() const;

    // Display file information
    void display() const;
};

#endif