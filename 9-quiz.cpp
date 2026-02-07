#include <iostream>
#include <memory>
using namespace std;
class Set{
    private:
        unique_ptr<int[]> data;
        int size_arr;
        int capacity;
    public:
        Set(){
            capacity = 10;
            data = make_unique<int[]>(capacity);
            size_arr = 0;
        }
        Set(int size){
            capacity = size;
            data = make_unique<int[]>(capacity);
            size_arr = 0;
        }
        ~Set(){
            // smart pointers automatic delete

        }
        Set(const Set& other) : size_arr(other.size_arr), capacity(other.capacity) {
            data = make_unique<int[]>(capacity);
            for (int i = 0; i < size_arr; ++i) {
                data[i] = other.data[i];
            }
        }

        Set(Set&& other) noexcept : data(move(other.data)), size_arr(other.size_arr), capacity(other.capacity) {
            other.size_arr = 0;
            other.capacity = 0;
        }
        Set& operator=(const Set& other) {
            if (this == &other) return *this;
            size_arr = other.size_arr;
            capacity = other.capacity;
            data = make_unique<int[]>(capacity);
            for (int i = 0; i < size_arr; ++i) {
                data[i] = other.data[i];
            }
            return *this;
        }

        Set& operator=(Set&& other) noexcept {
            if (this == &other) return *this;
            data = move(other.data);
            size_arr = other.size_arr;
            capacity = other.capacity;
            other.size_arr = 0;
            other.capacity = 0;
            return *this;
        }

        void addElement(int value){
                if (doesContain(value)) {
                    return; 
                }
                else if(size_arr == capacity){
                    capacity *= 2;
                    unique_ptr<int[]> new_data = make_unique<int[]>(capacity);
                    for(int i =0; i < size_arr ; i++){
                        new_data[i] = data[i];
                    }
                    data = move(new_data);

                    data[size_arr] = value;
                    size_arr++;
                }
                else{
                data[size_arr] = value;
                size_arr++;
                }
        }
        bool doesContain(int value)const{
           for (int i = 0; i < size_arr; i++){
                if(data[i] == value){
                    return true;
                }
            }
            return false;
        }
};