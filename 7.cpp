#include <iostream>
#include <vector>
#include <chrono>   // For time measurement
using namespace std;
using namespace std::chrono;

// Global counters for operations
long long comparisons = 0;
long long swaps = 0;

// Bubble Sort
void bubbleSort(vector<int> arr) {
    int n = arr.size();
    comparisons = swaps = 0;
    auto start = high_resolution_clock::now();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swaps++;
            }
        }
    }

    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);
    cout << "Bubble Sort: Time = " << duration.count() << "us, Comparisons = " 
         << comparisons << ", Swaps = " << swaps << endl;
}

// Insertion Sort
void insertionSort(vector<int> arr) {
    int n = arr.size();
    comparisons = swaps = 0;
    auto start = high_resolution_clock::now();

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            comparisons++;
            arr[j + 1] = arr[j];
            swaps++;
            j--;
        }
        comparisons++; // Last comparison fails
        arr[j + 1] = key;
    }

    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);
    cout << "Insertion Sort: Time = " << duration.count() << "us, Comparisons = " 
         << comparisons << ", Swaps = " << swaps << endl;
}

// Selection Sort
void selectionSort(vector<int> arr) {
    int n = arr.size();
    comparisons = swaps = 0;
    auto start = high_resolution_clock::now();

    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[minIdx])
                minIdx = j;
        }
        if (minIdx != i) {
            swap(arr[i], arr[minIdx]);
            swaps++;
        }
    }

    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);
    cout << "Selection Sort: Time = " << duration.count() << "us, Comparisons = " 
         << comparisons << ", Swaps = " << swaps << endl;
}

// Merge Sort
long long mergeComparisons = 0;
long long mergeSwaps = 0;

void merge(vector<int> &arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int i = 0; i < n2; i++) R[i] = arr[m + 1 + i];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        mergeComparisons++;
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
            mergeSwaps++;
        } else {
            arr[k++] = R[j++];
            mergeSwaps++;
        }
    }
    while (i < n1) arr[k++] = L[i++], mergeSwaps++;
    while (j < n2) arr[k++] = R[j++], mergeSwaps++;
}

void mergeSort(vector<int> &arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// Quick Sort
long long quickComparisons = 0;
long long quickSwaps = 0;

int partition(vector<int> &arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        quickComparisons++;
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
            quickSwaps++;
        }
    }
    swap(arr[i + 1], arr[high]);
    quickSwaps++;
    return i + 1;
}

void quickSort(vector<int> &arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Main function to test all sorts
int main() {
    vector<int> arr = {64, 34, 25, 12, 22, 11, 90, 45, 67, 33};

    cout << "Empirical analysis of sorting algorithms on sample array:\n\n";

    bubbleSort(arr);
    insertionSort(arr);
    selectionSort(arr);

    mergeComparisons = mergeSwaps = 0;
    auto start = high_resolution_clock::now();
    vector<int> mergeArr = arr;
    mergeSort(mergeArr, 0, mergeArr.size() - 1);
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);
    cout << "Merge Sort: Time = " << duration.count() << "us, Comparisons = "
         << mergeComparisons << ", Assignments = " << mergeSwaps << endl;

    quickComparisons = quickSwaps = 0;
    start = high_resolution_clock::now();
    vector<int> quickArr = arr;
    quickSort(quickArr, 0, quickArr.size() - 1);
    end = high_resolution_clock::now();
    duration = duration_cast<microseconds>(end - start);
    cout << "Quick Sort: Time = " << duration.count() << "us, Comparisons = "
         << quickComparisons << ", Swaps = " << quickSwaps << endl;

    return 0;
}
