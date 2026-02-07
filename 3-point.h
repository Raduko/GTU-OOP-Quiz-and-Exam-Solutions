#ifndef POINT_H
#define POINT_H
#include <iostream>
using namespace std;

class Point{

    private:
        double x;
        double y;
    public:
        Point(double a, double b) : x(a), y(b){}
        Point() : x(0.0), y(0.0){}
        Point(const Point& other){ //copy constructor
            x = other.x;
            y = other.y;
        }
        Point(Point&& other){ //move constructor
            x = other.x;
            y = other.y;

            other.x = 0.0;
            other.y = 0.0;
        }
        ~Point(){}
        void setX(double a);
        void setY(double b);
        double getX()const;
        double getY()const;
        
        Point& operator=(const Point& rhs);
        Point& operator=(Point&& rhs);
        Point operator+(const Point& rhs);
        bool operator==(const Point& rhs);
        friend ostream& operator<<(ostream& os, const Point& p);
};




#endif
