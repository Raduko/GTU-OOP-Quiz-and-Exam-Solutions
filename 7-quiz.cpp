#include <iostream>
#include <vector>
#include <cstdlib> // rand için
#include <ctime>   // time için (opsiyonel, rastgelelik artsın diye)

using namespace std;

// HINT kısmında istenen "Flag" mantığı için şekil tiplerini belirleyelim
enum ShapeType { CIRCLE, SQUARE, RECTANGLE };

// --- Part 1: Class Definitions (Sınıf Tanımları) ---

class Shape {
protected:
    double x;
    double y;
    ShapeType type; // Şekil tipini tutan bayrak (flag)

public:
    // Constructor
    Shape(double _x, double _y, ShapeType _t) : x(_x), y(_y), type(_t) {}

    // Virtual destructor (Polimorfizm için gerekli)
    virtual ~Shape() {}

    // Saf sanal fonksiyon (Her alt sınıf kendi çizimini yapmalı)
    virtual void draw() const = 0;

    // Karşılaştırma fonksiyonu (Virtual yapıyoruz ki override edilebilsin)
    virtual bool compare(Shape* other) {
        // 1. Adım: Tip kontrolü (Flag kontrolü)
        if (this->type != other->type) return false;
        
        // 2. Adım: Merkez (x, y) kontrolü
        if (this->x != other->x || this->y != other->y) return false;

        return true;
    }
};

class Circle : public Shape {
    double radius;
public:
    // Constructor: Base class constructor'ına "CIRCLE" tipini gönderiyoruz
    Circle(double x, double y, double r) : Shape(x, y, CIRCLE), radius(r) {}

    void draw() const override {
        cout << "Circle (r=" << radius << ") at (" << x << ", " << y << ")" << endl;
    }

    bool compare(Shape* other) override {
        // Önce Shape sınıfındaki temel kontrolleri (tip ve koordinat) yap
        if (!Shape::compare(other)) return false;

        // Tipler aynı olduğuna göre güvenle Circle'a dönüştürebiliriz (Casting)
        Circle* otherCircle = static_cast<Circle*>(other);
        
        // Yarıçap kontrolü
        return this->radius == otherCircle->radius;
    }
};

class Square : public Shape {
    double side;
public:
    Square(double x, double y, double s) : Shape(x, y, SQUARE), side(s) {}

    void draw() const override {
        cout << "Square (side=" << side << ") at (" << x << ", " << y << ")" << endl;
    }

    bool compare(Shape* other) override {
        if (!Shape::compare(other)) return false;

        Square* otherSquare = static_cast<Square*>(other);
        return this->side == otherSquare->side;
    }
};

class Rectangle : public Shape {
    double width, height;
public:
    Rectangle(double x, double y, double w, double h) : Shape(x, y, RECTANGLE), width(w), height(h) {}

    void draw() const override {
        cout << "Rectangle (" << width << "x" << height << ") at (" << x << ", " << y << ")" << endl;
    }

    bool compare(Shape* other) override {
        if (!Shape::compare(other)) return false;

        Rectangle* otherRect = static_cast<Rectangle*>(other);
        return (this->width == otherRect->width) && (this->height == otherRect->height);
    }
};

// --- Driver Code (Görseldeki fonksiyon) ---

Shape* rand_shape() {
    Shape* s = nullptr;
    double x = rand() % 100;
    double y = rand() % 100;

    // Görseldeki switch yapısının aynısı
    switch (rand() % 3) {
    case 0:
        s = new Circle(x, y, rand() % 100);
        break;
    case 1:
        s = new Square(x, y, rand() % 100);
        break;
    case 2:
        s = new Rectangle(x, y, rand() % 100, rand() % 100);
        break;
    }
    return s;
}

// --- Main Function (Görseldeki main) ---

int main() {
    srand(time(0)); // Her çalıştırmada farklı sayılar gelmesi için (opsiyonel)
    int i;
    vector<Shape*> vs;

    // Görseldeki manuel push_back işlemleri
    vs.push_back(new Square(0, 0, 10)); // vs[0]
    vs.push_back(new Square(0, 0, 10)); // vs[1] -> vs[0] ile aynı
    vs.push_back(new Circle(0, 0, 10)); // vs[2] -> vs[0] ile x,y aynı ama tipi farklı

    // Rastgele şekiller ekleme
    for (i = 0; i < 6; i++) vs.push_back(rand_shape());

    // Çizim döngüsü
    for (i = 0; i < vs.size(); i++) vs[i]->draw();

    cout << "---------------------------------" << endl;

    // Görseldeki compare testleri
    // vs[0] (Square) ile vs[1] (Square) aynı değerlere sahip -> 1 basmalı
    cout << "Compare vs[0] and vs[1]: " << vs[0]->compare(vs[1]) << endl; 

    // vs[0] (Square) ile vs[2] (Circle) farklı tipler -> 0 basmalı
    cout << "Compare vs[0] and vs[2]: " << vs[0]->compare(vs[2]) << endl; 

    // Bellek temizliği (Önemli, çünkü pointer kullanıyoruz)
    for (auto s : vs) delete s;

    return 0;
}