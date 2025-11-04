#include <iostream>//для ввода и вывода
#include <iomanip>//для форматирования вывода
#include <algorithm>//для sort
using namespace std;

class Vector {
private:
    int* arr;
    int n;
public:
    Vector(int n) : n(n) {//конструктор
        arr = new int[n];
        initializeArray();
    }

    Vector(const Vector& other) : n(other.n) {//конструктор копирования
        arr = new int[n];
        for (int i = 0; i < n; i++) {
            arr[i] = other.arr[i];
        }
    }

    Vector& operator=(const Vector& other) {//оператор присваивания
        if (this != &other) {
            delete[] arr;
            n = other.n;
            arr = new int[n];
            for (int i = 0; i < n; i++) {
                arr[i] = other.arr[i];
            }
        }
        return *this;
    }

    ~Vector() {//деструктор
        delete[] arr;
    }

    void initializeArray() {//инициализация массива
        for (int i = 0; i < n; i++) {
            arr[i] = i * i - 1;
            if (i % 2 != 0) arr[i] *= -1;// умножаем на -1 при нечетном индексе
        }
    }

    int& operator[](int index) {//перегрузка оператора индексации []
        return arr[index];
    }

    const int& operator[](int index) const {
        return arr[index];
    }

    int getSize() const {//метод получения размера
        return n;
    }

    void print1D() const {
        for (int i = 0; i < n; i++) {
            cout << setw(5) << arr[i];// setw(5) ставит ширину поля для вывода следующего элемента в 5 символов
        }
        cout << endl;
    }

    void sortDescending() {
        std::sort(arr, arr + n, greater<int>());// sort - функция из <algorithm>, arr - указатель на начало массива
        //arr + n - указатель на конец массива, greater<int>() - способ сортировки от большего к меньшему
    }

    Vector& operator++() {//префиксный инкремент
        for (int i = 0; i < n; i++) {
            ++arr[i];
        }
        return *this;
    }

    Vector operator++(int) {//постфиксный инкремент
        Vector temp(*this);
        for (int i = 0; i < n; i++) {
            arr[i]++;
        }
        return temp;
    }

    Vector& operator--() {//префиксный декремент
        for (int i = 0; i < n; i++) {
            --arr[i];
        }
        return *this;
    }

    Vector operator--(int) {//постфиксный декремент
        Vector temp(*this);
        for (int i = 0; i < n; i++) {
            arr[i]--;
        }
        return temp;
    }
};

class Matrix {
private:
    int** matrix;
    int rows;
    int cols;
public:
    Matrix(int r, int c) : rows(r), cols(c) {//конструктр
        matrix = new int* [rows];// выделение памяти. каждый элемент будет хранить адрес одномерного массива (одной строки будущей матрицы)
        for (int i = 0; i < rows; i++) {
            matrix[i] = new int[cols];//для каждой строки выделяем память под cols
        }
    }

    Matrix(const Matrix& other) : rows(other.rows), cols(other.cols) {//конструктор копирования
        matrix = new int* [rows];
        for (int i = 0; i < rows; i++) {
            matrix[i] = new int[cols];
            for (int j = 0; j < cols; j++) {
                matrix[i][j] = other.matrix[i][j];
            }
        }
    }

    Matrix& operator=(const Matrix& other) {//оператор присваивания
        if (this != &other) {
            for (int i = 0; i < rows; i++) {
                delete[] matrix[i];
            }
            delete[] matrix;

            rows = other.rows;
            cols = other.cols;
            matrix = new int* [rows];
            for (int i = 0; i < rows; i++) {
                matrix[i] = new int[cols];
                for (int j = 0; j < cols; j++) {
                    matrix[i][j] = other.matrix[i][j];
                }
            }
        }
        return *this;
    }

    ~Matrix() {//деструктор
        for (int i = 0; i < rows; i++) {
            delete[] matrix[i];//освобождаем память каждой строки матрицы
        }
        delete[] matrix;//освобождаем память массива указателей
    }

    int at(int i, int j) const {//получение значения элемента
        return matrix[i][j];
    }

    void setAt(int i, int j, int val) {//установка значения элемента
        matrix[i][j] = val;
    }

    int getRows() const {//получение количества строк
        return rows;
    }

    int getCols() const {//получение количества столбцов
        return cols;
    }

    void print2D() const {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << setw(5) << matrix[i][j];// setw(5) ставит ширину поля для вывода следующего элемента в 5 символов
            }
            cout << endl;
        }
    }

    Matrix& operator++() {//префиксный инкремент
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                ++matrix[i][j];
            }
        }
        return *this;
    }

    Matrix operator++(int) {//постфиксный инкремент
        Matrix temp(*this);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                matrix[i][j]++;
            }
        }
        return temp;
    }

    Matrix& operator--() {//префиксный декремент
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                --matrix[i][j];
            }
        }
        return *this;
    }

    Matrix operator--(int) {//постфиксный декремент
        Matrix temp(*this);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                matrix[i][j]--;
            }
        }
        return temp;
    }
};

Matrix convert1Din2D(const Vector& arr, int rows, int cols) {
    Matrix matrix(rows, cols);
    int index = 0;//счетчик, который будет бежать по элементам исходного одномерного массива arr

    for (int j = 0; j < cols; j++)//столбцы
    {
        for (int i = 0; i < rows; i++)//строки
        {
            matrix.setAt(i, j, arr[index++]);//присвоение значений по ij
        }
    }

    return matrix;
}

int main() {
    setlocale(LC_ALL, "Rus");
    int n = 18;
    int rows = 6, cols = 3;

    Vector arr(n);//в переменную arr записывается новый вектор

    cout << "Исходный массив (1D):" << endl;
    arr.print1D();

    arr.sortDescending();

    cout << "\nОтсортированный массив (1D):" << endl;
    arr.print1D();

    Matrix matrix = convert1Din2D(arr, rows, cols);//в переменную matrix записывается новая матрица

    cout << "\nДвумерный массив:" << endl;
    matrix.print2D();

    Vector arr_copy = arr;//копии для вывода
    Matrix matrix_copy = matrix;

    cout << "Исходный Vector:" << endl;
    arr_copy.print1D();

    cout << "После префиксного инкремента:" << endl;
    (++arr_copy).print1D();

    arr_copy = arr;//сбрасываем к исходному состоянию

    cout << "После префиксного декремента:" << endl;
    (--arr_copy).print1D();

    arr_copy = arr;

    cout << "После постфиксного инкремента:" << endl;
    (arr_copy++).print1D();

    arr_copy = arr;

    cout << "После постфиксного декремента:" << endl;
    (arr_copy--).print1D();

    cout << "\nИсходная Matrix:" << endl;
    matrix_copy.print2D();

    cout << "После префиксного инкремента:" << endl;
    (++matrix_copy).print2D();

    matrix_copy = matrix;

    cout << "После префиксного декремента:" << endl;
    (--matrix_copy).print2D();

    matrix_copy = matrix;

    cout << "После постфиксного инкремента:" << endl;
    (matrix_copy++).print2D();

    matrix_copy = matrix;

    cout << "После постфиксного декремента:" << endl;
    (matrix_copy--).print2D();

    return 0;
}