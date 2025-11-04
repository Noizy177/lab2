#include <iostream>
#include <cmath>
#include <string>
#include <algorithm>
#include <cstdlib>

class Fraction {
private:
    int num;//числитель
    int den;//знаменатель
    static int total;//счетчик

public:
    Fraction() : num(0), den(1) {
        total++;//увеличиваем счетчик при создании
    }

    Fraction(int n, int d) {//основной конструктор
        num = n;//устанавливаем числитель
        den = d;//устанавливаем знаменатель
        reduce();//сразу сокращаем дробь
        total++;//увеличиваем счетчик
    }

    Fraction(const Fraction& other) : num(other.num), den(other.den) {//конструктор копирования
        total++;//тоже увеличиваем счетчик
    }

    ~Fraction() {//деструктор
        total--;//уменьшаем счетчик при удалении
    }

    void reduce() {//сокращение дроби
        int common = gcd(std::abs(num), std::abs(den));//находим наибольший общий делитель
        num /= common;//делим числитель и знаменатель на НОД
        den /= common;

        if (den < 0) {//если знаменатель отрицательный, меняем знаки
            num *= -1;
            den *= -1;
        }
    }

    static int count() {//для получения количества объектов
        return total;
    }

    Fraction operator+(const Fraction& other) const {//перегрузка оператора сложения
        int n_new = num * other.den + other.num * den;
        int d_new = den * other.den;
        return Fraction(n_new, d_new);//создаем новую дробь
    }

    Fraction operator-(const Fraction& other) const {//перегрузка оператора вычитания
        int n_new = num * other.den - other.num * den;
        int d_new = den * other.den;
        return Fraction(n_new, d_new);
    }

    Fraction operator*(const Fraction& other) const {//перегрузка оператора умножения
        int n_new = num * other.num;
        int d_new = den * other.den;
        return Fraction(n_new, d_new);
    }

    Fraction operator/(const Fraction& other) const {//перегрузка оператора деления

        int n_new = num * other.den;
        int d_new = den * other.num;
        return Fraction(n_new, d_new);
    }

    friend std::ostream& operator<<(std::ostream& os, const Fraction& f) {//перегрузка оператора вывода
        os << f.num << "/" << f.den;//числитель/знаменатель
        return os;
    }

    static int gcd(int n, int m) {//для нахождения НОД
        while (m != 0) {
            int temp = m;//сохраняем текущий делитель
            m = n % m;//остаток от деления становится новым делителем
            n = temp;//старый делитель становится делимым
        }
        return std::abs(n);//возвращаем абсолютное значение
    }

    static void printAsFraction(double d_val) {//преобразование double в обыкновенную дробь
        const int prec = 7;//точность 7 знаков после запятой
        int p10 = 1;//степень для знаменателя
        for (int i = 0; i < prec; ++i) {
            p10 *= 10;
        }

        double d_abs = std::abs(d_val);//абсолютное значение
        int i_part = (int)d_abs;//целая часть
        double f_part = d_abs - i_part;//дробная часть

        int n_unred = (int)std::round(f_part * p10);//преобразуем дробную часть в целое число
        int d_unred = p10; //знаенатель 10^7

        int common = gcd(n_unred, d_unred);//сокращаем дробь
        int n_red = n_unred / common;
        int d_red = d_unred / common;

        if (d_val < 0) {//учитываем знак исходного числа
            i_part *= -1;
        }

        if (n_red == 0) {
            std::cout << d_val << " = " << i_part << "/1" << std::endl;//если дробная часть равна 0, выводим целое число
        }
        else {//объединяем целую и дробную части
            int final_n;
            if (d_val < 0) {
                final_n = i_part * d_red - n_red;
            }
            else {
                final_n = i_part * d_red + n_red;
            }

            std::cout << d_val << " = " << final_n << "/" << d_red << std::endl;
        }
    }

    static void printAsFraction(const char* s_val) {//преобразование строки в обыкновенную дробь
        std::string s(s_val);//char* в string
        std::cout << s;//выводим исходную строку

        size_t dot_pos = s.find('.');//ищем точку в строке

        if (dot_pos == std::string::npos) {//если точки нет - это целое число
            int i_val = std::stoi(s);
            std::cout << " = " << i_val << "/1" << std::endl;
            return;
        }

        std::string n_str = s;
        n_str.erase(dot_pos, 1);//удаляем точку из строки


        int f_len = s.length() - dot_pos - 1;//вычисляем длину дробной части

        if (f_len <= 0) {//если после точки ничего нет
            int i_val = std::stoi(s);
            std::cout << " = " << i_val << "/1" << std::endl;
            return;
        }

        int n = std::stoi(n_str);//преобразуем строку без точки в число

        //вычисляем знаменатель
        int d = 1;
        for (int i = 0; i < f_len; ++i) {
            d *= 10;
        }

        //сокращаем дробь
        int common = gcd(std::abs(n), std::abs(d));
        int final_n = n / common;
        int final_d = d / common;

        std::cout << " = " << final_n << "/" << final_d << std::endl;
    }
};

int Fraction::total = 0;//инициализация статической переменной

int main() {
    setlocale(LC_ALL, "Russian");

    std::cout << "\nСоздание дробей" << std::endl;

    Fraction f1(1, 4);
    std::cout << "дробь 1 (1/4): " << f1 << std::endl;
    std::cout << "Текущее количество объектов: " << Fraction::count() << std::endl;

    Fraction f2(5, 10);
    std::cout << "дробь 2 (5/10): " << f2 << std::endl;
    std::cout << "Текущее количество объектов: " << Fraction::count() << std::endl;

    Fraction f3(3, 4);
    std::cout << "дробь 3: " << f3 << std::endl;
    std::cout << "Текущее количество объектов: " << Fraction::count() << std::endl;

    std::cout << "\nАрифметические операции" << std::endl;

    Fraction sum = f1 + f3;
    std::cout << f1 << " + " << f3 << " = " << sum << std::endl;

    Fraction diff = f3 - f2;
    std::cout << f3 << " - " << f2 << " = " << diff << std::endl;

    Fraction prod = f1 * f2;
    std::cout << f1 << " * " << f2 << " = " << prod << std::endl;

    Fraction quot = f3 / f2;
    std::cout << f3 << " / " << f2 << " = " << quot << std::endl;

    Fraction f_red(2, 8);
    std::cout << "\nСокращение (2/8): " << f_red << std::endl;

    std::cout << "Текущее количество объектов после операций: " << Fraction::count() << std::endl;

    std::cout << "\nРабота статических методов" << std::endl;

    int n1 = 36;
    int m1 = 48;
    int common = Fraction::gcd(n1, m1);
    std::cout << "НОД чисел " << n1 << " и " << m1 << " = " << common << std::endl;

    std::cout << "\nВывод double как обыкновенной дроби:" << std::endl;
    Fraction::printAsFraction(0.43);
    Fraction::printAsFraction(0.25);
    Fraction::printAsFraction(0.75);
    Fraction::printAsFraction(1.5);

    std::cout << "\nВывод char* как обыкновенной дроби:" << std::endl;
    Fraction::printAsFraction("0.125");
    Fraction::printAsFraction("2.5");
    Fraction::printAsFraction("0");
    Fraction::printAsFraction("2");

    return 0;
}