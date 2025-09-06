#include <iostream>
using namespace std;
void InstertionSortInterleaved(int *numbers, const int size, const int start_index, const int gap){
    int i = 0;
    int j = 0;
    int temp = 0;
    for (i = start_index + gap; i < size; i = i + gap) {
        j = i;
        while (j-gap >= start_index && numbers[j] < numbers[j-gap]){
            temp = numbers[j];
            numbers[j] = numbers[j - gap];
            numbers[j - gap] = temp;
            j = j-gap;
        }
    }
}

void ShellSort(int *numbers, const int size, const int gaps){
    for (int i = gaps; i > 0 ; i = i / 2) {
        for (int j = 0; j < i; ++j) {
            InstertionSortInterleaved(numbers,size,j,i);
        }
    }
}

int main(){
    const int SIZE = 9;
    int numbers[SIZE] = {5, 10, 18, 2, 0, 3, 6, 99, 8};
    ShellSort(numbers,SIZE,5);
    for (int i = 0; i < SIZE; ++i) {
        cout << numbers[i] << endl;
    }
}