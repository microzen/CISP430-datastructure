#include <iostream>

using namespace std;

void Merge(int *numbers, const int left, const int mid, const int right) {
    const int _SIZE = (right - left) + 1;
    int temp[_SIZE];
    int index = 0;
    int leftIndex = left;
    int rightIndex = mid + 1;
    while (leftIndex <= mid && rightIndex <= right) {
        if (numbers[leftIndex] < numbers[rightIndex]) {
            temp[index] = numbers[leftIndex];
            leftIndex++;
        } else {
            temp[index] = numbers[rightIndex];
            rightIndex++;
        }
        index++;
    }
    while (leftIndex <= mid) {
        temp[index] = numbers[leftIndex];
        index++;
        leftIndex++;
    }

    index = 0;
    leftIndex = left;
    while (leftIndex < rightIndex){
        numbers[leftIndex] = temp[index];
        leftIndex++;
        index++;
    }
}

void MergeSort(int *numbers, const int left, const int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        MergeSort(numbers, left, mid);
        MergeSort(numbers, mid + 1, right);
        Merge(numbers, left, mid, right);
    }
}

int main() {
    const int _SIZE = 8;
    int numbers[_SIZE] = { 10, 2, 78, 4, 45, 32, 7, 11 };
    MergeSort(numbers, 0, _SIZE - 1);

    for (int i = 0; i < _SIZE; ++i) {
        cout << numbers[i] << " ";
    }
    cout << "\n";
}