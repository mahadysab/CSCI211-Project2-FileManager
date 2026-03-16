#include "TextFile.h"

// Default constructor
TextFile::TextFile() : File("", "txt")
{
    charCount = 0;
}

// Constructor
TextFile::TextFile(string n, int count) : File(n, "txt")
{
    charCount = count;
}

// Return character count
int TextFile::getCharCount() const
{
    return charCount;
}

// Size of a text file = number of characters
// Each ASCII character = 1 byte
int TextFile::getSize() const
{
    return charCount;
}

// Display properties of the text file
void TextFile::display() const
{
    cout << "File Name: " << name << "." << type << endl; 
    cout << "Type: " << type << endl;
    cout << "Character Count: " << charCount << endl;
    cout << "Size (bytes): " << getSize() << endl;
}