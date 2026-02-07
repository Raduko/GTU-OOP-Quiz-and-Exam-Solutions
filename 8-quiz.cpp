#include <iostream>
#include <vector>
using namespace std;

template <class T>
class ShapeContainer{
    private:
        vector<T*> vec;
    public:
        ShapeContainer(){}
        ~ShapeContainer(){}
        void addShape(T* s){
            vec.push_back(s);

        }
        double totalArea()const{
            double total = 0.0;
            for(auto &i : vec){
                total += i->area();
            }
            return total;
        }
        int totalCircles(){
            int total_circles = 0;
            for(auto&i : vec){
                if(dynamic_cast<Circle*>(i)){
                    total_circles++;
                }
            }
            return total_circles;
        }
    
};

int main(){
    ShapeContainer<Shape> container;
    Circle c1(2.0);
    Circle c2(3.0);
    Rectangle r1(1.0,1.0);
    Rectangle r2(2.0,2.0);

    
    
    container.addShape(&c1);
    container.addShape(&c2);
    
    container.addShape(&r1);
    container.addShape(&r2);

    cout << "all areas: " << container.totalArea() << endl;
    cout << "total circles: " << container.totalCircles() << endl;
}
