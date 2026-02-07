#include <iostream>
#include <vector>
#include <list>
using namespace std;

class Container{
    protected:
        list<int> data;
    public:
        Container(){}
        virtual ~Container(){}
        virtual bool empty() = 0;
        virtual void add(int value) = 0;
        virtual int remove() = 0;
    

};

class Stack : public Container{
    public:
    Stack(){}
    bool empty()override{
        return data.empty();
    }
    void add(int value){
        data.push_back(value);
    } 
    int remove()override{
        int value = data.back();
        data.pop_back();
        return value;

    }

};


class Queue : public Container{
    public:
    Queue(){}
    bool empty()override{
        return data.empty();
    }
    void add(int value){
        data.push_back(value);
    } 
    int remove()override{
        int value = data.front();
        data.pop_front();
        return value;

    }

};


void clearContainer(vector<Container*> container){
    for(auto c : container){
        // Container icindeki elemanları stack ya da queue bosalana kadar silmeye devam
        while(!c->empty()){
            c->remove();
        }
    }
}

int main(){
    Queue q1;
    Stack s1;
    q1.add(4);
    q1.add(6);
    s1.add(1);
    s1.add(3);
    vector<Container*> container;
    container.push_back(&q1);
    container.push_back(&s1);
    clearContainer(container);

}