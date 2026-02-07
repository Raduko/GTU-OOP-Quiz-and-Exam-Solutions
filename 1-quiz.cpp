#include <iostream>
#include <iomanip>
using namespace std;

int postIncrement(int& x){
    int temp = x;
    x = x + 1;
    return temp;
}
int preIncrement(int& x){
    x = x + 1;
    return x;
}

int main(){
    float x = 10.032;
    float y = 14.13;
    bool flag;
    flag = (x==y);
    if(flag){
        cout << "comparison true\n";

    }
    else cout << "comparison false \n";
    cout.setf(ios::fixed);
    cout.precision(6);
    cout << "for " << x <<  "and " << y  << endl;

    return 0;

}

