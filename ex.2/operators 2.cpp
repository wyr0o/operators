#include <iostream>
#include <Windows.h>

class Fraction
{
private:
    int numerator_;
    int denominator_;

    void reduce() {
        int a = numerator_ < 0 ? -numerator_ : numerator_;
        int b = denominator_ < 0 ? -denominator_ : denominator_;

        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        int gcd = a;

        numerator_ /= gcd;
        denominator_ /= gcd;

        if (denominator_ < 0) {
            numerator_ = -numerator_;
            denominator_ = -denominator_;
        }
    }

public:
    Fraction(int numerator, int denominator) : numerator_(numerator), denominator_(denominator) {
        if (denominator_ == 0) {
            throw "Denominator cannot be zero";
        }
        reduce();
    }

    friend std::ostream& operator<<(std::ostream& os, const Fraction& f) {
        os << f.numerator_;
        if (f.denominator_ != 1) {
            os << "/" << f.denominator_;
        }
        return os;
    }

    Fraction operator+(const Fraction& other) const {
        int new_numerator = numerator_ * other.denominator_ + other.numerator_ * denominator_;
        int new_denominator = denominator_ * other.denominator_;
        return Fraction(new_numerator, new_denominator);
    }

    Fraction operator-(const Fraction& other) const {
        int new_numerator = numerator_ * other.denominator_ - other.numerator_ * denominator_;
        int new_denominator = denominator_ * other.denominator_;
        return Fraction(new_numerator, new_denominator);
    }

    Fraction operator*(const Fraction& other) const {
        int new_numerator = numerator_ * other.numerator_;
        int new_denominator = denominator_ * other.denominator_;
        return Fraction(new_numerator, new_denominator);
    }

    Fraction operator/(const Fraction& other) const {
        if (other.numerator_ == 0) {
            throw "Division by zero";
        }
        int new_numerator = numerator_ * other.denominator_;
        int new_denominator = denominator_ * other.numerator_;
        return Fraction(new_numerator, new_denominator);
    }

    Fraction operator-() const {
        return Fraction(-numerator_, denominator_);
    }

    Fraction& operator++() {
        numerator_ += denominator_;
        reduce();
        return *this;
    }

    Fraction operator++(int) {
        Fraction temp = *this;
        ++(*this);
        return temp;
    }

    Fraction& operator--() {
        numerator_ -= denominator_;
        reduce();
        return *this;
    }

    Fraction operator--(int) {
        Fraction temp = *this;
        --(*this);
        return temp;
    }

    bool operator==(const Fraction& other) const {
        return numerator_ * other.denominator_ == other.numerator_ * denominator_;
    }

    bool operator!=(const Fraction& other) const {
        return !(*this == other);
    }

    bool operator<(const Fraction& other) const {
        return numerator_ * other.denominator_ < other.numerator_ * denominator_;
    }

    bool operator>(const Fraction& other) const {
        return other < *this;
    }

    bool operator<=(const Fraction& other) const {
        return !(other < *this);
    }

    bool operator>=(const Fraction& other) const {
        return !(*this < other);
    }
};

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    try {
        int num1, den1, num2, den2;

        std::cout << "Введите числитель дроби 1: ";
        std::cin >> num1;
        std::cout << "Введите знаменатель дроби 1: ";
        std::cin >> den1;

        std::cout << "Введите числитель дроби 2: ";
        std::cin >> num2;
        std::cout << "Введите знаменатель дроби 2: ";
        std::cin >> den2;

        Fraction f1(num1, den1);
        Fraction f2(num2, den2);

        std::cout << "\nРезультаты операций:\n";
        std::cout << f1 << " + " << f2 << " = " << (f1 + f2) << std::endl;
        std::cout << f1 << " - " << f2 << " = " << (f1 - f2) << std::endl;
        std::cout << f1 << " * " << f2 << " = " << (f1 * f2) << std::endl;
        std::cout << f1 << " / " << f2 << " = " << (f1 / f2) << std::endl;
        std::cout << "Унарный минус для " << f1 << " = " << (-f1) << std::endl;

        Fraction f3 = f1;
        Fraction f4 = f1;

        std::cout << "\nДемонстрация инкремента/декремента:\n";
        std::cout << "Исходная дробь 1: " << f1 << std::endl;
        std::cout << "++" << f1 << " * " << f2 << " = " << (++f3 * f2) << std::endl;
        std::cout << "Значение дроби 1 после префиксного инкремента: " << f3 << std::endl;

        std::cout << f1 << "-- * " << f2 << " = " << (f4-- * f2) << std::endl;
        std::cout << "Значение дроби 1 после постфиксного декремента: " << f4 << std::endl;

    }
    catch (const char* error) {
        std::cout << "Ошибка: " << error << std::endl;
    }

    return 0;
}