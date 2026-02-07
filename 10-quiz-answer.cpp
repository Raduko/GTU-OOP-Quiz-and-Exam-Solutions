#include <iostream>

#include <memory>

#include <vector>

#include <random>

#include <stdexcept>

#include <type_traits>

 

template<typename T>

class Matrix {

private:

    int n; // rows

    int m; // columns

    std::unique_ptr<std::unique_ptr<T[]>[]> data;

 

public:

    // Constructor: n x m matrix with all zero entries

    Matrix(int rows, int cols) : n(rows), m(cols) {

        if (rows <= 0 || cols <= 0) {

            throw std::invalid_argument("Matrix dimensions must be positive");

        }

       

        data = std::make_unique<std::unique_ptr<T[]>[]>(n);

        for (int i = 0; i < n; ++i) {

            data[i] = std::make_unique<T[]>(m);

            for (int j = 0; j < m; ++j) {

                data[i][j] = T(0);

            }

        }

    }

 

    // Destructor (smart pointers handle cleanup automatically)

    ~Matrix() = default;

 

    // random() method to fill matrix with random values

    void random() {

        std::random_device rd;

        std::mt19937 gen(rd());

       

        if constexpr (std::is_integral<T>::value) {

            // Integer: random values between 0 and 100

            std::uniform_int_distribution<T> dis(0, 100);

            for (int i = 0; i < n; ++i) {

                for (int j = 0; j < m; ++j) {

                    data[i][j] = dis(gen);

                }

            }

        } else if constexpr (std::is_floating_point<T>::value) {

            // Double: random values between -1.0 and 1.0

            std::uniform_real_distribution<T> dis(-1.0, 1.0);

            for (int i = 0; i < n; ++i) {

                for (int j = 0; j < m; ++j) {

                    data[i][j] = dis(gen);

                }

            }

        }

    }

 

    // [] operator: returns row as std::vector (1-indexed)

    std::vector<T> operator[](int row) const {

        if (row < 1 || row > n) {

            throw std::out_of_range("Row index out of bounds");

        }

       

        std::vector<T> result(m);

        for (int j = 0; j < m; ++j) {

            result[j] = data[row - 1][j];

        }

        return result;

    }

 

    // set method: sets entry at (r, c) to v (1-indexed)

    void set(int r, int c, T v) {

        if (r < 1 || r > n || c < 1 || c > m) {

            throw std::out_of_range("Index out of bounds");

        }

        data[r - 1][c - 1] = v;

    }

 

    // Get method for convenience (1-indexed)

    T get(int r, int c) const {

        if (r < 1 || r > n || c < 1 || c > m) {

            throw std::out_of_range("Index out of bounds");

        }

        return data[r - 1][c - 1];

    }

 

    // Get dimensions

    int rows() const { return n; }

    int cols() const { return m; }

 

    // Iterator class

    class Iterator {

    private:

        Matrix<T>* matrix;

        int currentRow;

        int currentCol;

 

    public:

        Iterator(Matrix<T>* mat, int row, int col)

            : matrix(mat), currentRow(row), currentCol(col) {}

 

        // Dereference operator

        T& operator*() {

            if (currentRow > matrix->n) {

                throw std::out_of_range("Iterator out of range");

            }

            return matrix->data[currentRow - 1][currentCol - 1];

        }

 

        // Pre-increment operator

        Iterator& operator++() {

            if (currentRow > matrix->n) {

                return *this;

            }

           

            currentCol++;

            if (currentCol > matrix->m) {

                currentCol = 1;

                currentRow++;

            }

            return *this;

        }

 

        // Post-increment operator

        Iterator operator++(int) {

            Iterator temp = *this;

            ++(*this);

            return temp;

        }

 

        // Equality operators

        bool operator==(const Iterator& other) const {

            return matrix == other.matrix &&

                   currentRow == other.currentRow &&

                   currentCol == other.currentCol;

        }

 

        bool operator!=(const Iterator& other) const {

            return !(*this == other);

        }

    };

 

    // Begin and end iterators

    Iterator begin() {

        return Iterator(this, 1, 1);

    }

 

    Iterator end() {

        return Iterator(this, n + 1, 1);

    }

 

    // Print matrix for testing

    void print() const {

        for (int i = 1; i <= n; ++i) {

            for (int j = 1; j <= m; ++j) {

                std::cout << get(i, j) << " ";

            }

            std::cout << std::endl;

        }

    }

};