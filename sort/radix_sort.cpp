#include <vector>
#include <queue>
#include <iostream>

using namespace std;

int getBigest(const int *numbers, const int size) {
    int bigest = 0;
    for (int i = 0; i < size; ++i) {
        if (numbers[i] > bigest) bigest = numbers[i];
    }
    return bigest;
}

// LSD sort
void RadisSort(int *numbers, const int size) {
    int bigest = getBigest(numbers, size);
    int index = 0;
    vector<queue<int>> bucket(10);

    for (int d = 1; d <= bigest; d = d * 10) {
        for (int i = 0; i < size; ++i) {
            bucket[(numbers[i] / d) % 10].push(numbers[i]);
        }
        index = 0;for (int i = 0; i < 10; ++i) {
            while (!bucket[i].empty()) {
                numbers[index] = bucket[i].front();
                bucket[i].pop();
                index++;
            }
        }
    }
}

int main() {
    const int NUMBERS_SIZE = 8;

    int numbers[NUMBERS_SIZE] = {10, 2, 78, 4, 45, 32, 7, 11};

    RadisSort(numbers, NUMBERS_SIZE);
    for (int i = 0; i < NUMBERS_SIZE; ++i) {
        cout << numbers[i] << endl;
    }
}