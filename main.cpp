#include <iostream>
#include "Linker_EX/linker_tst.h"

int Multiply(int a, int b){
   return a*b;
}
int main() {
    linker_tst linkerTst;
    int result = 0;

//    result = linkerTst.Add(1,2);
//    std::cout << result << std::endl;

    result = Multiply(2,2);
    std::cout << result << std::endl;

    return 0;
}
