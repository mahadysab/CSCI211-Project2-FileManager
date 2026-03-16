#ifndef FILE_H
#define FILE_H

#include <string>
#include <iostream>
using namespace std;

class File
{
protected:
    string name;
    string type;

public:
    File();
    File(string n, string t);

    string getName() const;
    string getType() const;

    virtual int getSize() const = 0;
    virtual void display() const = 0;
};

#endif