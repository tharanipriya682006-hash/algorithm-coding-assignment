#include <iostream>
#include <vector>
using namespace std;

int main() {
    string pattern = "AABAACAABAA";
    int m = pattern.length();

    vector<int> lps(m, 0);  // LPS array initialized to 0
    int len = 0;             // Length of the previous longest prefix suffix
    int i = 1;               // Start from 1 since lps[0] = 0

    // Build the LPS array
    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;           // Increase length of current LPS
            lps[i] = len;    // Assign to LPS array
            i++;             // Move to next character
        } else {
            if (len != 0) {
                len = lps[len - 1]; // Fall back to previous LPS
            } else {
                lps[i] = 0;   // No prefix-suffix match
                i++;
            }
        }
    }

    // Print the LPS array
    cout << "LPS array for pattern \"" << pattern << "\":" << endl;
    for (int i = 0; i < m; i++) {
        cout << lps[i] << " ";
    }
    cout << endl;

    return 0;
}
