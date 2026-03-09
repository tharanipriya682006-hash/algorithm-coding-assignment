#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    string filename = "example.txt";  // Name of the file
    ifstream file(filename);          // Open file for reading

    if (!file) {  // Check if file opening failed
        cerr << "Error: Could not open the file '" << filename << "'." << endl;
        return 1; // Exit with error code
    }

    string line;
    cout << "Contents of the file:" << endl;

    // Read file line by line
    while (getline(file, line)) {
        cout << line << endl;
    }

    file.close(); // Close the file
    return 0;     // Successful execution
}
