#include <iostream>
#include <stdlib> // rand, srand, exit için
using namespace std;

class Circle {
    private:
        double x_loc, y_loc;
        double radius;

        // Kontrol mekanizması
        void validCheck(double r) {
            if (r <= 0) {
                cout << "Hata: Yaricap pozitif olmali!" << endl;
                exit(1); // Programı sonlandır
            }
        }

    public:
        // 1. Constructor: Member Initializer List kullanıldı
        // validCheck ÇAĞRILDI
        Circle(double r) : radius(r), x_loc(0.0), y_loc(0.0) {
            validCheck(r); 
        }

        // 2. Constructor: Random (Argümansız)
        Circle() {
            // Random üretimi
            radius = (rand() % 10) + 1.0; 
            x_loc = rand() % 100;
            y_loc = rand() % 100;
            validCheck(radius); // Ne olur ne olmaz kontrolü çağırdık
        }

        // 3. Constructor: Hepsi parametreli
        // Member Initializer List kullanıldı
        Circle(double x, double y, double r) : x_loc(x), y_loc(y), radius(r) {
            validCheck(r); // Kontrol ÇAĞRILDI
        }

        // Getterlar: Class içinde tanımlı -> INLINE (İstenen bu)
        double getXloc() const { return x_loc; }
        double getYloc() const { return y_loc; }
        double getRadius() const { return radius; }

        // Setterlar: Sadece başlıkları var -> Class dışında tanımlanacak (NOT INLINE)
        void setXloc(double x);
        void setYloc(double y);
        void setRadius(double r);
};

// --- CLASS DIŞI TANIMLAMALAR (NOT INLINE İÇİN) ---

void Circle::setXloc(double x) {
    x_loc = x;
}

void Circle::setYloc(double y) {
    y_loc = y;
}

void Circle::setRadius(double r) {
    validCheck(r); // Değiştirirken de kontrol etmeliyiz
    radius = r;
}