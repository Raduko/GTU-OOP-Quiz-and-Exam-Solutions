#include <iostream>

using namespace std;

// GETUvector sinifi - dinamik bellek yonetimi ile double elemanlar tutar
class GETUvector {
private:
    double* data;           // Dinamik dizi
    size_t sz;              // Mevcut eleman sayisi
    size_t capacity;        // Toplam kapasite
    static int objectCount; // Bellekte kac tane nesne oldugu

public:
    // Constructor
    GETUvector(size_t initial_capacity = 10) : sz(0), capacity(initial_capacity) {
        data = new double[capacity];
        objectCount++;
    }

    // Destructor
    ~GETUvector() {
        delete[] data;
        objectCount--;
    }

    // Copy Constructor
    GETUvector(const GETUvector& other) : sz(other.sz), capacity(other.capacity) {
        data = new double[capacity];
        for (size_t i = 0; i < sz; i++) {
            data[i] = other.data[i];
        }
        objectCount++;
    }

    // Move Constructor
    GETUvector(GETUvector&& other) noexcept : data(other.data), sz(other.sz), capacity(other.capacity) {
        other.data = nullptr;
        other.sz = 0;
        other.capacity = 0;
        objectCount++;
    }

    // Copy Assignment Operator
    GETUvector& operator=(const GETUvector& other) {
        if (this != &other) {
            delete[] data;
            sz = other.sz;
            capacity = other.capacity;
            data = new double[capacity];
            for (size_t i = 0; i < sz; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    // Move Assignment Operator
    GETUvector& operator=(GETUvector&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            sz = other.sz;
            capacity = other.capacity;
            other.data = nullptr;
            other.sz = 0;
            other.capacity = 0;
        }
        return *this;
    }

    // Kapasite arttirma fonksiyonu
    void resize() {
        capacity *= 2;
        double* newData = new double[capacity];
        for (size_t i = 0; i < sz; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }

    // Tek bir double eleman ekleme
    void push_back(double value) {
        if (sz >= capacity) {
            resize();
        }
        data[sz++] = value;
    }

    // operator+= : tek eleman ekleme
    GETUvector& operator+=(double value) {
        push_back(value);
        return *this;
    }

    // operator+= : baska bir GETUvector ekleme
    GETUvector& operator+=(const GETUvector& other) {
        for (size_t i = 0; i < other.sz; i++) {
            push_back(other.data[i]);
        }
        return *this;
    }

    // operator+ : iki GETUvector'u birlestirme
    GETUvector operator+(const GETUvector& other) const {
        GETUvector result(*this);
        result += other;
        return result;
    }

    // operator+ : tek eleman ekleme (yeni vector doner)
    GETUvector operator+(double value) const {
        GETUvector result(*this);
        result += value;
        return result;
    }

    // Pre-increment operator (++vec)
    GETUvector& operator++() {
        for (size_t i = 0; i < sz; i++) {
            data[i]++;
        }
        return *this;
    }

    // Post-increment operator (vec++)
    GETUvector operator++(int) {
        GETUvector temp(*this);
        ++(*this);
        return temp;
    }

    // Pre-decrement operator (--vec)
    GETUvector& operator--() {
        for (size_t i = 0; i < sz; i++) {
            data[i]--;
        }
        return *this;
    }

    // Post-decrement operator (vec--)
    GETUvector operator--(int) {
        GETUvector temp(*this);
        --(*this);
        return temp;
    }

    // operator<< : Ekrana yazdirma
    friend ostream& operator<<(ostream& os, const GETUvector& vec) {
        os << "[";
        for (size_t i = 0; i < vec.sz; i++) {
            os << vec.data[i];
            if (i < vec.sz - 1) os << ", ";
        }
        os << "]";
        return os;
    }

    // Indeks erisimi (lvalue)
    double& operator[](size_t index) {
        return data[index];
    }

    // Indeks erisimi (rvalue)
    const double& operator[](size_t index) const {
        return data[index];
    }

    // Double dizisi alarak ekleme
    void addArray(const double* arr, size_t count) {
        for (size_t i = 0; i < count; i++) {
            push_back(arr[i]);
        }
    }

    // Boyut bilgisi
    size_t size() const {
        return sz;
    }

    // Bellekte kac tane GETUvector nesnesi oldugunu donen static metod
    static int getObjectCount() {
        return objectCount;
    }
};

// Static uye degiskeninin tanimlanmasi
int GETUvector::objectCount = 0;

// Test main fonksiyonu
int main() {
    cout << "=== GETUvector Test Programi ===" << endl << endl;

    // 1. Nesne olusturma ve eleman ekleme
    cout << "1. GETUvector olusturma ve eleman ekleme:" << endl;
    GETUvector vec1;
    vec1 += 1.5;
    vec1 += 2.5;
    vec1 += 3.5;
    cout << "vec1: " << vec1 << endl;
    cout << "Bellekteki nesne sayisi: " << GETUvector::getObjectCount() << endl << endl;

    // 2. operator+ ile yeni vector olusturma
    cout << "2. operator+ ile yeni vector olusturma:" << endl;
    GETUvector vec2 = vec1 + 4.5;
    cout << "vec2 (vec1 + 4.5): " << vec2 << endl;
    cout << "Bellekteki nesne sayisi: " << GETUvector::getObjectCount() << endl << endl;

    // 3. Iki vector'u birlestirme
    cout << "3. Iki vector'u birlestirme:" << endl;
    GETUvector vec3;
    vec3 += 10.0;
    vec3 += 20.0;
    cout << "vec3: " << vec3 << endl;
    GETUvector vec4 = vec1 + vec3;
    cout << "vec4 (vec1 + vec3): " << vec4 << endl;
    cout << "Bellekteki nesne sayisi: " << GETUvector::getObjectCount() << endl << endl;

    // 4. Pre ve post increment
    cout << "4. Increment operatorleri:" << endl;
    cout << "vec1 (oncesi): " << vec1 << endl;
    ++vec1;
    cout << "vec1 (++vec1 sonrasi): " << vec1 << endl;
    vec1++;
    cout << "vec1 (vec1++ sonrasi): " << vec1 << endl << endl;

    // 5. Pre ve post decrement
    cout << "5. Decrement operatorleri:" << endl;
    --vec1;
    cout << "vec1 (--vec1 sonrasi): " << vec1 << endl;
    vec1--;
    cout << "vec1 (vec1-- sonrasi): " << vec1 << endl << endl;

    // 6. Dizi ekleme
    cout << "6. Dizi ekleme:" << endl;
    double arr[] = {100.5, 200.5, 300.5};
    GETUvector vec5;
    vec5.addArray(arr, 3);
    cout << "vec5 (dizi eklendi): " << vec5 << endl;
    cout << "Bellekteki nesne sayisi: " << GETUvector::getObjectCount() << endl << endl;

    // 7. Indeks erisimi
    cout << "7. Indeks erisimi:" << endl;
    cout << "vec5[0] = " << vec5[0] << endl;
    cout << "vec5[1] = " << vec5[1] << endl;
    vec5[0] = 999.9;
    cout << "vec5[0] degistirildi: " << vec5 << endl << endl;

    // 8. Boyut bilgisi
    cout << "8. Boyut bilgisi:" << endl;
    cout << "vec5 boyutu: " << vec5.size() << endl << endl;

    cout << "Program sonu - bellekteki nesne sayisi: " << GETUvector::getObjectCount() << endl;

    return 0;
}
