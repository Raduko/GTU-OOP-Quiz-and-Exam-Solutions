#include <iostream>
#include <string>
using namespace std;

int main(){

    string str1 = "Hello";
    string str2 = "World";
    string str3 = str1;

    cout << "Str1:  " << str1 << "Str2: " << str2 << "Str3: " << str3 << endl;
    if(str1 < str2){
        cout << "Str1 is less than str2" << endl;
    }

    return 0;
}