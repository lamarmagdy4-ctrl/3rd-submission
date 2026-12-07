#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

class Sorter {
public:
    void mergeSort(int arr[], int l, int r);
    void quickSort(int arr[], int low, int high, long long& counter);
    void quickSortM3(int arr[], int low, int high, long long& counter);

private:
    void merge(int arr[], int l, int m, int r);
    int partition(int arr[], int low, int high, long long& counter);
    int partitionM3(int arr[], int low, int high, long long& counter);
    int medianOfThree(int arr[], int low, int high, long long& counter);
};

void Sorter::merge(int arr[], int l, int m, int r) {
    int n1=m-l+1, n2=r-m;
    vector<int> L(n1), R(n2);
    for(int i=0;i<n1;i++) L[i]=arr[l+i];
    for(int j=0;j<n2;j++) R[j]=arr[m+1+j];
    int i=0,j=0,k=l;
    while(i<n1&&j<n2) arr[k++]=(L[i]<=R[j])?L[i++]:R[j++];
    while(i<n1) arr[k++]=L[i++];
    while(j<n2) arr[k++]=R[j++];
}

void Sorter::mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;

        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

int Sorter::partition(int arr[], int low, int high, long long& counter) {
    int i = low - 1;
    int pivot = arr[high];

    for (int j = low; j < high; j++) {
        counter++;

        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i+1], arr[high]);

    return i + 1;
}

void Sorter::quickSort(int arr[], int low, int high, long long& counter) {
    if (low < high) {
        int pivotIndex = partition(arr, low, high, counter);

        quickSort(arr, low, pivotIndex - 1, counter);
        quickSort(arr, pivotIndex + 1, high, counter);
    }
}

int Sorter::medianOfThree(int arr[], int low, int high, long long& counter) {
    int mid = low + (high - low) / 2;

    counter++;
    if (arr[low] > arr[mid]) {
        swap(arr[low], arr[mid]);
    }

    counter++;
    if (arr[low] > arr[high]) {
        swap(arr[low], arr[high]);
    }

    counter++;
    if (arr[mid] > arr[high]) {
        swap(arr[mid], arr[high]);
    }

    swap(arr[mid], arr[high]);

    return high;
}

int Sorter::partitionM3(int arr[], int low, int high, long long& counter) {
    medianOfThree(arr, low, high, counter);

    return partition(arr, low, high, counter);
}

void Sorter::quickSortM3(int arr[], int low, int high, long long& counter) {
    if (low < high) {
        int pivotIndex = partitionM3(arr, low, high, counter);

        quickSortM3(arr, low, pivotIndex - 1, counter);
        quickSortM3(arr, pivotIndex + 1, high, counter);
    }
}

int main() {
    Sorter s;
    int tmp[8];
    int a[] = {64,25,12,22,11,90,45,34};
    int n = 8;
    long long counter = 0;

    // Merge Sort
    copy(a, a+n, tmp);
    s.mergeSort(tmp, 0, n-1);
    cout << "MS: ";
    for (int x : tmp) cout << x << " ";
    cout << endl;

    // Quick Sort
    counter = 0;
    copy(a, a+n, tmp);
    s.quickSort(tmp, 0, n-1, counter);
    cout << "QS: ";
    for (int x : tmp) cout << x << " ";
    cout << endl;

    // Quick Sort on sorted array
    int sorted[] = {1,2,3,4,5,6,7,8};

    counter = 0;
    copy(sorted, sorted+n, tmp);
    s.quickSort(tmp, 0, n-1, counter);
    cout << "QS sorted: ";
    for (int x : tmp) cout << x << " ";
    cout << endl;

    // Median-of-Three Quick Sort
    counter = 0;
    copy(sorted, sorted+n, tmp);
    s.quickSortM3(tmp, 0, n-1, counter);
    cout << "QSM3 sorted: ";
    for (int x : tmp) cout << x << " ";
    cout << endl;

    // Section 3: Comparison tests

    int randomArray[] = {
        8,3,15,1,12,6,10,4,16,2,14,7,11,5,13,9
    };

    int sortedArray[] = {
        1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16
    };

    int reverseArray[] = {
        16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1
    };

    int temp[16];
    long long qsCounter = 0;
    long long m3Counter = 0;

    // Random array
    copy(randomArray, randomArray+16, temp);
    s.quickSort(temp, 0, 15, qsCounter);

    copy(randomArray, randomArray+16, temp);
    s.quickSortM3(temp, 0, 15, m3Counter);

    cout << "\nRandom array:" << endl;
    cout << "QS comparisons: " << qsCounter << endl;
    cout << "QSM3 comparisons: " << m3Counter << endl;

    // Sorted array
    qsCounter = 0;
    m3Counter = 0;

    copy(sortedArray, sortedArray+16, temp);
    s.quickSort(temp, 0, 15, qsCounter);

    copy(sortedArray, sortedArray+16, temp);
    s.quickSortM3(temp, 0, 15, m3Counter);

    cout << "\nSorted array:" << endl;
    cout << "QS comparisons: " << qsCounter << endl;
    cout << "QSM3 comparisons: " << m3Counter << endl;

    // Reverse sorted array
    qsCounter = 0;
    m3Counter = 0;

    copy(reverseArray, reverseArray+16, temp);
    s.quickSort(temp, 0, 15, qsCounter);

    copy(reverseArray, reverseArray+16, temp);
    s.quickSortM3(temp, 0, 15, m3Counter);

    cout << "\nReverse sorted array:" << endl;
    cout << "QS comparisons: " << qsCounter << endl;
    cout << "QSM3 comparisons: " << m3Counter << endl;

    return 0;
}
