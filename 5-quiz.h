#ifndef PERSON_H
#define PERSON_H
#include <iostream>
#include <string>
using namespace std;

namespace GTUSpace{
class Person{
    private:
        string name;
    public:
        Person(string name) : name(name){}
        ~Person(){}
        string getName()const{return name;}
        void setName(string name){this->name = name;}

};
}

#endif