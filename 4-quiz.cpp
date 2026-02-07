#include <iostream>
using namespace std;

class Container{
    private:
        Circle* arr;
        int size;
        int capacity;
    public:
        Container(){
            size = 0;
            capacity = 10;
            arr = new Circle[capacity];
        }
        Container(int c) : capacity(c), size(0){
            arr = new Circle[capacity];
        }
        ~Container() {
        delete[] arr;
    }
        void add(const Circle& c){
            if(size == capacity){
                capacity *= 2;
                Circle* temp_arr = new Circle[capacity];
                for(int i  = 0 ; i < size; i++){
                    temp_arr[i] = arr[i];
                }
                delete[] arr;
                arr = temp_arr;
                
            }
            arr[size] = c;
            size++;

        }
        void get(int index, Circle& c)const{
            if(index < 0 || index > size){
                throw runtime_error("out of index!");
            }
            cout << arr[index].get() << endl;
        }
        int getSize()const{return size;}

}