#include <iostream>
#include <vector>
using namespace std;

// Function to build LPS array for the pattern
vector<int> computeLPS(const string &pattern) {
    int m = pattern.length();
    vector<int> lps(m, 0);
    int len = 0;
    int i = 1;

    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }

    return lps;
}

// KMP search function
void KMPSearch(const string &text, const string &pattern) {
    int n = text.length();
    int m = pattern.length();

    vector<int> lps = computeLPS(pattern);
    vector<int> occurrences; // Store starting indices of pattern matches

    int i = 0; // index for text
    int j = 0; // index for pattern

    while (i < n) {
        if (text[i] == pattern[j]) {
            i++;
            j++;
        }

        if (j == m) {
            occurrences.push_back(i - j); // Match found at i-j
            j = lps[j - 1]; // Continue searching
        } else if (i < n && text[i] != pattern[j]) {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }

    // Print results
    if (occurrences.empty()) {
        cout << "Pattern not found in the text." << endl;
    } else {
        cout << "Pattern found at indices: ";
        for (int idx : occurrences)
            cout << idx << " ";
        cout << endl;
    }
}

int main() {
    string text = "CATSABCBCABCDOGSABCBCABC";
    string pattern = "ABCBCABC";

    KMPSearch(text, pattern);

    return 0;
}
