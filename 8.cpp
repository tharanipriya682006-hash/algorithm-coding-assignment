#include <iostream>
#include <string>
#include <vector>
#include <chrono>
using namespace std;
using namespace std::chrono;

// Naive String Search
void naiveSearch(const string &text, const string &pattern) {
    int n = text.length();
    int m = pattern.length();
    int comparisons = 0;

    auto start = high_resolution_clock::now();

    vector<int> indices; // to store occurrences
    for (int i = 0; i <= n - m; i++) {
        int j;
        for (j = 0; j < m; j++) {
            comparisons++;
            if (text[i + j] != pattern[j])
                break;
        }
        if (j == m)
            indices.push_back(i);
    }

    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);

    cout << "Naive Search:\n";
    cout << "Pattern found at indices: ";
    for (int idx : indices)
        cout << idx << " ";
    cout << "\nComparisons = " << comparisons << ", Time = " << duration.count() << "us\n\n";
}

// KMP Algorithm
vector<int> computeLPS(const string &pattern, int &comparisons) {
    int m = pattern.length();
    vector<int> lps(m, 0);
    int len = 0;
    int i = 1;

    while (i < m) {
        comparisons++;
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

void KMPSearch(const string &text, const string &pattern) {
    int n = text.length();
    int m = pattern.length();
    int comparisons = 0;

    auto start = high_resolution_clock::now();

    vector<int> lps = computeLPS(pattern, comparisons);
    vector<int> indices;

    int i = 0, j = 0;
    while (i < n) {
        comparisons++;
        if (text[i] == pattern[j]) {
            i++; j++;
        }
        if (j == m) {
            indices.push_back(i - j);
            j = lps[j - 1];
        } else if (i < n && text[i] != pattern[j]) {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }

    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);

    cout << "KMP Search:\n";
    cout << "Pattern found at indices: ";
    for (int idx : indices)
        cout << idx << " ";
    cout << "\nComparisons = " << comparisons << ", Time = " << duration.count() << "us\n\n";
}

int main() {
    string text = "CATSABCBCABCDOGSABCBCABC";
    string pattern = "ABCBCABC";

    naiveSearch(text, pattern);
    KMPSearch(text, pattern);

    return 0;
}
