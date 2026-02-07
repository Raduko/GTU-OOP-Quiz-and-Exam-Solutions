#include "3-point.h"
#include <iostream>

using namespace std;

void Point::setX(double a){x = a;}
void Point::setY(double b){y = b;}
double Point::getX()const{return x;}
double Point::getY()const{return Y;}

Point& Point::operator=(const Point& rhs){
    if(this != &rhs){
        x = rhs.x;
        y = rhs.y;
    }
    return *this;
}
Point& Point::operator=(Point&& rhs){
    if(this != &rhs){
        x = rhs.x;
        y = rhs.y;

        rhs.x = 0.0;
        rhs.y = 0.0;
    }
    return *this;
}
Point Point::operator+(const Point& rhs){
    Point temp;
    temp.x = x + rhs.x;
    temp.y = y + rhs.y;

    return temp;
}
bool Point::operator==(const Point& rhs){
    return (x == rhs.x && y == rhs.y);
}
ostream& operator<<(ostream& os, const Point& p){
    os << "(" << p.x << "," << p.y << ")";
    return os;
}
