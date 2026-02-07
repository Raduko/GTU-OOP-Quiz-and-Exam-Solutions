#include <iostream>
#include <vector>
#include <shape.h>
using namespace std;


template <class T>
class ShapeContainer{
    private:
        vector<T*> v;
    public:
        ShapeContainer(){}
        ~ShapeContainer(){}
        void addShape(T& shape){
            v.push_back(&shape);
        } 
        double totalArea()const{
            double tot_area = 0.0;
            for(auto i: v){
                tot_area += i->area();
            }
            return tot_area;
        }
        int numberOfCircles()const{
            int number_of_circles = 0;
            for(auto i: v){
                if(dynamic_cast<Circle*>(i) ){
                    number_of_circles++;
                }
            }
            return number_of_circles;
        }
};

int main(){

    ShapeContainer<Shape> container;
    Circle c1,c2;
    Rectangle r1,r2,r3;
    container.addShape(c1);
    container.addShape(c2);
    container.addShape(r1);
    container.addShape(r2);
    container.addShape(r3);

    cout << "all areas total: " << container.totalArea()<<endl;
    cout << "number of stored circles: " << container.numberOfCircles() << endl;
    return 0;
}