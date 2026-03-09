#include <iostream>
#include <string>
#include <vector> // Useful for storing lists of elements that can grow/shrink dynamically

using namespace std;

int main() {
    string text;
    string pattern = "the";  // The substring to search for

    cout << "Enter the string: ";
    getline(cin, text);

    vector<int> indices;  // To store matching indices
    int n = text.length();
    int m = pattern.length();

    // Naive search algorithm
    for (int i = 0; i <= n - m; i++) {
        int j;
        for (j = 0; j < m; j++) {
            if (text[i + j] != pattern[j])
                break;
        }
        if (j == m) {
            indices.push_back(i);  // Match found at index i
        }
    }

    // Print results
    if (indices.empty()) {
        cout << "Pattern not found in the string." << endl;
    } else {
        cout << "Pattern found at indices: ";
        for (int idx : indices) {
            cout << idx << " ";
        }
        cout << endl;
    }

    return 0;
}
