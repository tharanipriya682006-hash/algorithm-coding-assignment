#include <iostream>
#include <fstream> // Provides file stream classes for reading/writing files
#include <sstream> // Provides string streams for parsing strings
#include <string>
#include <vector>

using namespace std;

int main() {
    string filename = "students.csv";  // CSV file name
    ifstream file(filename);

    if (!file) {
        cerr << "Error: Could not open the file '" << filename << "'." << endl;
        return 1;
    }

    string line;
    int row = 0;  // Row counter

    cout << "Searching for names containing 'ai' in " << filename << "...\n";

    while (getline(file, line)) {
        row++;
        stringstream ss(line);
        string cell;
        int col = 0;  // Column counter

        while (getline(ss, cell, ',')) {  // Split line by comma
            col++;
            if (cell.find("ai") != string::npos) {
                cout << "Found 'ai' in cell at Row " << row << ", Column " << col 
                     << " (Value: " << cell << ")" << endl;
            }
        }
    }

    file.close();
    return 0;
}
