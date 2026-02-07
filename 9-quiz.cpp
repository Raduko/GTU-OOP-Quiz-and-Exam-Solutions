#include <iostream>
#include <cstring>
#include <stdexcept>
#include <vector>

using namespace std;

class error_class : public exception{
    private:
        string msg;
    public:
        error_class(const string m){
            msg = m;
        }
        const char* what()const override noexcept{
            return msg.c_str();
        }
};

template<class T>
class Set{
    private:
        vector<T> data;
    public:
        Set(){}
        ~Set(){} // vector automatically delete  from stack
        Set(const Set& other){
            if(this != &other){
                for(auto it = other.data.begin(); it != other.data.end(); it++){
                    data.push_back(*it);
                }
            }
        }
        Set& operator=(const Set& other){
            if(this != &other){
                data.clear();   
                for(auto it = other.data.begin(); it != other.data.end(); it++){
                    data.push_back(*it);
                }
            }
            return *this;
        }
        void add(T e){
            
            for(auto it = data.begin(); it!=data.end(); it++){
                if(*it == e){
                    throw(error_class("this element already in set!"));
                }
            }
            data.push_back(e);
        }
        void remove(T e){
            for(auto it = data.begin(); it!= data.end(); it++ ){
                if(*it == e){
                    data.erase(it);
                    return;
                }
            }
            throw(error_class("that element not found in set!"));
        }
        bool isMember(T e){
            for(auto it = data.begin(); it!= data.end(); it++ ){
                if(*it == e){
                    return true;
                }
            }
            return false;
        }





};