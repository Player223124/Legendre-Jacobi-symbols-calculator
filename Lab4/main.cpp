#include <iostream>

// Функция для вычисления НОД (наибольшего общего делителя)
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

// Функция проверки на прстоту
bool is_prime(int num) {
    for (int i = 2; i < num; i++) {
        if (num % i == 0) return false;
    }
    return true;
}

// Функция для вычисления символа Лежандра
int legendre_symbol(int a, int p) {
    if (gcd(a, p) != 1)
        return 0; // Если НОД(a, p) != 1, то символ Лежандра равен 0
    int result = 1;
    // Используем критерий Эйлера для вычисления символа Лежандра
    while (a != 0) {
        while (a % 2 == 0) {
            a /= 2;
            int r = p % 8;
            if (r == 3 || r == 5)
                result = -result;
        }
        std::swap(a, p);
        if (a % 4 == p % 4 && p % 4 == 3)
            result = -result;
        a %= p;
    }
    if (p == 1)
        return result;
    return 0;
}

// Функция для вычисления символа Якоби
int jacobi_symbol(int a, int n) {
    if (a == 0)
        return n == 1 ? 1 : 0;
    if (a == 1)
        return 1;
    int twos = 0;
    while (a % 2 == 0) {
        a /= 2;
        twos++;
    }
    int result;
    if (twos % 2 == 0)
        result = 1;
    else {
        int r = n % 8;
        if (r == 1 || r == 7)
            result = 1;
        else
            result = -1;
    }
    if (a == 1)
        return result;
    return result * jacobi_symbol(n % a, a);
}

int main() {
    setlocale(LC_ALL, "RUS");
    int a, p;

    while (true) {
        std::cout << "Введите числа a и p: ";
        std::cin >> a >> p;

        if (is_prime(p)) {
            int legendre = legendre_symbol(a, p);
            std::cout << "Символ Лежандра (" << a << "/" << p << ") = " << legendre << std::endl;
        }
        else {
            int jacobi = jacobi_symbol(a, p);
            std::cout << "Символ Якоби (" << a << "/" << p << ") = " << jacobi << std::endl;
        }
        std::cout << std::endl;
    }
    
    return 0;
}
