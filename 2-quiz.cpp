#include <iostream>
using namespace std;

bool IsSorted(int *arr, int num){

        for(int i = 0; i < num - 1; i++){
            if(arr[i] < arr[i+1]){
                
            }
            else{
                return false;
            }
        }
    return true;
}