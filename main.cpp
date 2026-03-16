// main.cpp
// Project 2 - File Collection Manager

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <limits>
#include "TextFile.h"
#include "ImageFile.h"
using namespace std;

void printFiles(const vector<File*>& files, int index = 0) {
    if (index >= (int)files.size()) return;
    files[index]->display();
    cout << endl;
    printFiles(files, index + 1);
}

vector<File*> filterFiles(const vector<File*>& files, string type, int index = 0) {
    if (index >= (int)files.size()) return vector<File*>();
    vector<File*> result = filterFiles(files, type, index + 1);
    if (files[index]->getType() == type)
        result.insert(result.begin(), files[index]);
    return result;
}

static void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void readFromFile(vector<File*>& files) {
    ifstream in("files.txt");
    if (!in.is_open()) { cout << "  [ERROR] Could not open files.txt\n"; return; }
    int added = 0;
    string line;
    while (getline(in, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
            line.pop_back();
        if (line.empty()) continue;
        istringstream ss(line);
        string type;
        ss >> type;
        if (type == "txt") {
            string name; int chars;
            ss >> name >> chars;
            files.push_back(new TextFile(name, chars));
            added++;
        } else if (type == "gif") {
            string name, x; int rows, cols, depth;
            ss >> name >> rows >> x >> cols >> depth;
            files.push_back(new ImageFile(name, rows, cols, depth));
            added++;
        } else {
            cout << "  [WARN] Unknown type '" << type << "' - skipping.\n";
        }
    }
    in.close();
    cout << "  [OK] Loaded " << added << " file(s) from files.txt\n";
}

void createImageFile(vector<File*>& files) {
    cout << "\n-- Create Image File --\n";
    string name; int rows, cols, depth;
    cout << "  Name (no extension): "; cin >> name;
    cout << "  Rows               : "; cin >> rows;
    cout << "  Columns            : "; cin >> cols;
    cout << "  Color depth (bits) : "; cin >> depth;
    clearInput();
    files.push_back(new ImageFile(name, rows, cols, depth));
    cout << "  [OK] Image file '" << name << ".gif' added.\n";
}

void createTextFile(vector<File*>& files) {
    cout << "\n-- Create Text File --\n";
    string name; int chars;
    cout << "  Name (no extension): "; cin >> name;
    cout << "  Character count    : "; cin >> chars;
    clearInput();
    files.push_back(new TextFile(name, chars));
    cout << "  [OK] Text file '" << name << ".txt' added.\n";
}

int main() {
    vector<File*> files;
    int choice;
    do {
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
            case 1: readFromFile(files); break;
            case 2: createImageFile(files); break;
            case 3: createTextFile(files); break;
            case 4:
                cout << "-- All Files (" << files.size() << " total) --\n\n";
                if (files.empty()) cout << "  (no files in collection)\n";
                else printFiles(files);
                break;
            case 5: {
                vector<File*> imageOnly = filterFiles(files, "gif");
                cout << "-- Image Files (" << imageOnly.size() << " total) --\n\n";
                if (imageOnly.empty()) cout << "  (no image files in collection)\n";
                else printFiles(imageOnly);
                break;
            }
            case 6: {
                vector<File*> textOnly = filterFiles(files, "txt");
                cout << "-- Text Files (" << textOnly.size() << " total) --\n\n";
                if (textOnly.empty()) cout << "  (no text files in collection)\n";
                else printFiles(textOnly);
                break;
            }
            case 7: cout << "Goodbye!\n"; break;
            default: cout << "  Invalid option. Please enter 1-7.\n";
        }
    } while (choice != 7);

    for (int i = 0; i < (int)files.size(); i++) delete files[i];
    files.clear();
    return 0;
}