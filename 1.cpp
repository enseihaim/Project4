#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

template <typename T>
class Matrix {
private:
    T** data;
    int rows;
    int cols;

public:
    Matrix(int r, int c) {
        rows = r;
        cols = c;
        data = new T * [rows];
        for (int i = 0; i < rows; i++) {
            data[i] = new T[cols];
        }
    }


    ~Matrix() {
        for (int i = 0; i < rows; i++) {
            delete[] data[i];
        }
        delete[] data;
    }


    void input() {
        cout << "Введіть елементи матриці:" << endl;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << "[" << i << "][" << j << "]: ";
                cin >> data[i][j];
            }
        }
    }


    void random(int min, int max) {
        srand(time(0));
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                data[i][j] = rand() % (max - min + 1) + min;
            }
        }
    }


    void print() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << data[i][j] << "\t";
            }
            cout << endl;
        }
    }


    Matrix operator+(Matrix& m) {
        Matrix result(rows, cols);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                result.data[i][j] = data[i][j] + m.data[i][j];
            }
        }
        return result;
    }


    Matrix operator-(Matrix& m) {
        Matrix result(rows, cols);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                result.data[i][j] = data[i][j] - m.data[i][j];
            }
        }
        return result;
    }


    Matrix operator*(Matrix& m) {
        Matrix result(rows, cols);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                result.data[i][j] = data[i][j] * m.data[i][j];
            }
        }
        return result;
    }


    Matrix operator/(Matrix& m) {
        Matrix result(rows, cols);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                result.data[i][j] = data[i][j] / m.data[i][j];
            }
        }
        return result;
    }


    T findMax() {
        T max = data[0][0];
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (data[i][j] > max) {
                    max = data[i][j];
                }
            }
        }
        return max;
    }

    T findMin() {
        T min = data[0][0];
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (data[i][j] < min) {
                    min = data[i][j];
                }
            }
        }
        return min;
    }
};

int main() {
    Matrix<int> m1(3, 3);
    Matrix<int> m2(3, 3);

    cout << "Матриця 1 (випадкові значення):" << endl;
    m1.random(1, 10);
    m1.print();

    cout << "\nМатриця 2 (випадкові значення):" << endl;
    m2.random(1, 10);
    m2.print();

    cout << "\nДодавання матриць:" << endl;
    Matrix<int> sum = m1 + m2;
    sum.print();

    cout << "\nВіднімання матриць:" << endl;
    Matrix<int> diff = m1 - m2;
    diff.print();

    cout << "\nМноження матриць (поелементне):" << endl;
    Matrix<int> mult = m1 * m2;
    mult.print();

    cout << "\nМаксимальний елемент у матриці 1: " << m1.findMax() << endl;
    cout << "Мінімальний елемент у матриці 1: " << m1.findMin() << endl;
}