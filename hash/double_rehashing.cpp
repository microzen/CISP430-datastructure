#include <iostream>
using namespace std;
int h1(int key){
    return key%11;
}
int h2(int key){
    return 7-key%7;
}

int main(){
    int key = 27;
    int size = 11;
    for (int i = 0; i < 10; ++i) {
        cout << ((h1(key) + i * h2(key))%size) << endl;

    }
}