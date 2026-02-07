#include <iostream>
#include <cstring>
#include <stdexcept>
using namespace std;

class GTUString{
    private:
        char* data;
    public:
        GTUString(){
            data = new char[1];
            data[0] = '\0';
        }
        GTUString(const char* d){
            data = new char[strlen(d)+1];
            strcpy(data,d);
        }
        ~GTUString(){
            delete[] data;
        }
        GTUString(const GTUString& other){
            data = new char[strlen(other.data) + 1];
            strcpy(data,other.data);
        }
        GTUString(GTUString&& other) noexcept{
            
            data = other.data;
            other.data = nullptr;
        }
        GTUString& operator=(const GTUString& other){
            if(this != &other){
                if(data){
                    delete[] data;
                }
                //data = nullptr;
                data = new char[strlen(other.data) + 1];
                strcpy(data,other.data);
                

            }
            return *this;
        }
        GTUString& operator=(GTUString&& other) noexcept{
            if(this != &other){
                if(data){
                    delete[] data;
                }
                data = other.data;
                other.data = nullptr;
            }
            return *this;
        }
        bool operator==(const char* str){
            return (strcmp(data,str) == 0);
        }
        bool operator==(const GTUString& other){
            return (strcmp(data,other.data) == 0);
        }
        int len()const{
            return strlen(data);
        }
        GTUString& operator+=(const GTUString& other){
            char* new_data = new char[strlen(data) + strlen(other.data) + 1];

            for(int i = 0; i < strlen(data) + 1; i++){
                new_data[i] = data[i];
            }
            for(int i = 0; i < strlen(other.data) + 1; i++){
                new_data[i + strlen(data)] = other.data[i];
            }
            delete[] data;
            data = new_data;
            return *this;
        }
        char& operator[](int index){
            return data[index];
        }
        friend ostream& operator<<(ostream& os, const GTUString& other){
            for(int i = 0; i < strlen(other.data)  ; i++){
                os << other.data[i];
            }
            return os;
        }

};