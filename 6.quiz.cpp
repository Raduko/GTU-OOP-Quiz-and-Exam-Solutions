#include <iostream>

using namespace std;
class Money{
    private:
        int tam, partial;
    public:
        Money(int a, int b) : tam(a), partial(b){}
        Money() : tam(0), partial(0){}
        int getTam()const{return tam;}
        int getPartial()const{return partial;}
        void setTam(int a){ tam = a; };
        void setPartial(int b){ partial = b; }
        virtual void print()const = 0;
        virtual ~Money(){}


};

class YTL : public Money{
    public:
        YTL() : Money(){}
        YTL(int a, int b) : Money(a,b){}
        void print()const override{
            cout << getTam() << "." << getPartial() << endl;
        }
        YTL add(const Dollar& d1, double rate ){
            
        }
};