#include "File.h"

// Default constructor
File::File()
{
    name = "";
    type = "";
}

// Constructor with parameters
File::File(string n, string t)
{
    name = n;
    type = t;
}

// Return file name
string File::getName() const
{
    return name;
}

// Return file type
string File::getType() const
{
    return type;
}