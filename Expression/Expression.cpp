//
// Created by Microzenas on 9/20/23.
//
#include <stack>
#include <queue>
#include <string>

using namespace std;

int main(){

    stack<char> st;
    queue<char> qu;

    string str = "(1+2)-(3+4)*5";

    for(int i = 0; i < str.length(); i++){
        char ch = str[i];
        if(isnumber(str[i])){
            qu.push(str[i]);
        }else{
            switch (str[i]) {
                case '(':
                    st.push(ch);
                case ')':
                    do{
                        if(st.)
                    } while (true)

            }
        }
    }

}