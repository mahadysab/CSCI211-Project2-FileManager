
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <limits>
#include "TextFile.h"
#include "ImageFile.h"
using namespace std;

void printFiles(const vector<File*>& files, int index = 0) {
 
    // Base case: we've gone past the last element, so stop
    if (index >= (int)files.size()) {
        return;
    }
 
    // Print the current file using polymorphic display
    files[index]->display();
    cout << endl;
 
    // Recursive call: move to the next file
    printFiles(files, index + 1);
}
 

vector<File*> filterFiles(const vector<File*>& files, string type, int index = 0) {
 
    // Base case: reached the end, return empty vector
    if (index >= (int)files.size()) {
        return vector<File*>();
    }
 
    // Recursive call: get the filtered result for the rest of the vector
    vector<File*> result = filterFiles(files, type, index + 1);
 
    // Check if the current file's type matches what we want
    if (files[index]->getType() == type) {
        // Insert at the front to maintain original order
        result.insert(result.begin(), files[index]);
    }
 
    return result;
}
 
 

static void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
 
 
// MENU OPTION 1 readFromFile
// Opens files.txt and reads each line.
// Parses the type txt or gif and creates the appropriate
// derived object using 'new', then stores it as a File* in the vector.
// This is the FACTORY pattern: we decide which object to create
// based on the type string, but store it as the base class pointer.
void readFromFile(vector<File*>& files) {
 
    // Try to open files.txt in the current directory
    ifstream in("files.txt");
    if (!in.is_open()) {
        cout << "  [ERROR] Could not open files.txt\n";
        return;
    }
 
    int added = 0;
    string line;
 
    // Read one line at a time
    while (getline(in, line)) {
 
        // Clean up carriage returns and trailing spaces (Windows files)
        while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
            line.pop_back();
        if (line.empty()) continue;
 
        // Use istringstream to parse the line word by word
        istringstream ss(line);
        string type;
        ss >> type;   // first word is the type: "txt" or "gif"
 
        if (type == "txt") {
            // Format: txt <name> <charCount>
            string name;
            int    chars;
            ss >> name >> chars;
            files.push_back(new TextFile(name, chars));  // store as File*
            added++;
        }
        else if (type == "gif") {
            // Format: gif <name> <rows> x <cols> <colorDepth>
            string name, x;   // 'x' absorbs the literal 'x' between numbers
            int    rows, cols, depth;
            ss >> name >> rows >> x >> cols >> depth;
            files.push_back(new ImageFile(name, rows, cols, depth));  // store as File*
            added++;
        }
        else {
            cout << "  [WARN] Unknown type '" << type << "' - skipping.\n";
        }
    }
 
    in.close();
    cout << "  [OK] Loaded " << added << " file(s) from files.txt\n";
}
 
// MENU OPTION 2: createImageFile
// Asks the user for image properties and creates a new ImageFile.
// Stored as File* in the vector upcasting - derived to base
void createImageFile(vector<File*>& files) {
    cout << "\n-- Create Image File --\n";
    string name;
    int rows, cols, depth;
 
    cout << "  Name (no extension): "; cin >> name;
    cout << "  Rows               : "; cin >> rows;
    cout << "  Columns            : "; cin >> cols;
    cout << "  Color depth (bits) : "; cin >> depth;
    clearInput();
 
    // new ImageFile(...) creates object on the heap
    // stored as File* — this is upcasting (derived -> base pointer)
    files.push_back(new ImageFile(name, rows, cols, depth));
    cout << "  [OK] Image file '" << name << ".gif' added.\n";
}
 
 
// MENU OPTION 3: createTextFile
// Asks the user for text file properties and creates a new TextFile.
// Stored as File* in the vector ,upcasting - derived to base
void createTextFile(vector<File*>& files) {
    cout << "\n-- Create Text File --\n";
    string name;
    int chars;
 
    cout << "  Name (no extension): "; cin >> name;
    cout << "  Character count    : "; cin >> chars;
    clearInput();
 
    // new TextFile creates object on the heap
    // stored as File*  upcasting ,derived -> base pointer
    files.push_back(new TextFile(name, chars));
    cout << "  [OK] Text file '" << name << ".txt' added.\n";
}
 
// MAIN
// Creates the vector<File*> collection and runs the menu loop.
// At the end, deletes all dynamically allocated objects to
// prevent memory leaks.

int main() {
 
    // vector of File pointers - can hold TextFile* or ImageFile*
    // because both are derived from File (polymorphism)
    vector<File*> files;
 
    int choice;
 
    do {
        // Display the main menu
        cout << "\n+--------------------------------------+\n";
        cout << "|       FILE COLLECTION MANAGER        |\n";
        cout << "+--------------------------------------+\n";
        cout << "|  1) Read from a File (files.txt)     |\n";
        cout << "|  2) Create an Image File             |\n";
        cout << "|  3) Create a Text File               |\n";
        cout << "|  4) Print All Files                  |\n";
        cout << "|  5) Print Image Files                |\n";
        cout << "|  6) Print Text Files                 |\n";
        cout << "|  7) Quit                             |\n";
        cout << "+--------------------------------------+\n";
        cout << "Choice: ";
        cin >> choice;
        clearInput();
        cout << "\n";
 
        switch (choice) {
 
            case 1:
                // Read and parse files.txt, add to vector
                readFromFile(files);
                break;
 
            case 2:
                // Manually create one ImageFile and add to vector
                createImageFile(files);
                break;
 
            case 3:
                // Manually create one TextFile and add to vector
                createTextFile(files);
                break;
 
            case 4:
                // from HW9 call printFiles recursively on the full vector
                cout << "-- All Files (" << files.size() << " total) --\n\n";
                if (files.empty())
                    cout << "  (no files in collection)\n";
                else
                    printFiles(files);   // recursive  visits every file
                break;
 
            case 5: {
                // HW9 filterFiles returns a new vector with only gif files
                // then printFiles prints them recursively
                vector<File*> imageOnly = filterFiles(files, "gif");
                cout << "-- Image Files (" << imageOnly.size() << " total) --\n\n";
                if (imageOnly.empty())
                    cout << "  (no image files in collection)\n";
                else
                    printFiles(imageOnly);   // recursive print on filtered result
                break;
            }
 
            case 6: {
                // HW9 filterFiles returns a new vector with only "txt" files
                // then printFiles prints them recursively
                vector<File*> textOnly = filterFiles(files, "txt");
                cout << "-- Text Files (" << textOnly.size() << " total) --\n\n";
                if (textOnly.empty())
                    cout << "  (no text files in collection)\n";
                else
                    printFiles(textOnly);   // recursive print on filtered result
                break;
            }
 
            case 7:
                cout << "Goodbye!\n";
                break;
 
            default:
                cout << "  Invalid option. Please enter 1-7.\n";
        }
 
    } while (choice != 7);
 
    // MEMORY CLEANUP:
    // We used 'new' to create each File object, so we must
    // use 'delete' to free the memory. Without this, we have
    // a memory leak the objects stay in memory after the
    // program ends.
    for (int i = 0; i < (int)files.size(); i++)
        delete files[i];
 
    files.clear();  // empty the vector of now dangling pointers
 
    return 0;
}