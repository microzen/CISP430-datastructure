#include <iostream>
using namespace std;

void InsertionSort(int *numbers,const int size){
    int j = 0;
    int temp = 0;
    for (int i = 1; i < size; ++i) {
        j = i;
        while(j > 0 && numbers[j] < numbers[j-1]){
            temp = numbers[j];
            numbers[j] = numbers[j - 1];
            numbers[j -1] = temp;
            j--;
        }
    }
}

int main(){
    int NUMBERS_SIZE = 8;
    int numbers[] = { 10, 2, 78, 4, 45, 32, 7, 11 };
    InsertionSort(numbers,NUMBERS_SIZE);
    for (int i = 0; i < NUMBERS_SIZE; ++i) {
        cout << numbers[i] << endl;
    }
}