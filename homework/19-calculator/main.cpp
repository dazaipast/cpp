#include <iostream>
#include <iomanip>

using Operation = double (*)(double, double);

double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    return a / b;
}

Operation selectOperation(int mode) {
    Operation operations[4]{add, subtract, multiply, divide};
    if (mode < 1 || mode > 4) {
        return nullptr;
    }
    return operations[mode - 1];
}

double calculate(double a, double b, Operation op) {
    return op(a, b);
}

void printHistory(const double* history, int count) {
    if (count == 0) {
        std::cout << "Empty\n";
        return;
    }
    const double* p = history;
    const double* end = history + count;
    while (p != end) {
        if (p != history) {
            std::cout << ' ';
        }
        std::cout << *p;
        ++p;
    }
    std::cout << '\n';
}

int main() {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "1 add\n";
    std::cout << "2 subtract\n";
    std::cout << "3 multiply\n";
    std::cout << "4 divide\n";
    std::cout << "5 history\n";
    std::cout << "0 exit\n";

    double history[10]{};
    int stored = 0;

    int mode = 0;
    while (std::cin >> mode) {
        if (mode == 0) {
            std::cout << "Bye\n";
            return 0;
        }
        if (mode == 5) {
            printHistory(history, stored);
            continue;
        }

        Operation op = selectOperation(mode);
        if (op == nullptr) {
            std::cout << "Invalid command\n";
            continue;
        }

        double a = 0;
        double b = 0;
        if (!(std::cin >> a >> b)) {
            return 0;
        }
        if (mode == 4 && b == 0) {
            std::cout << "Division by zero\n";
            continue;
        }

        double result = calculate(a, b, op);
        std::cout << "Result: " << result << '\n';
        if (stored < 10) {
            history[stored] = result;
            ++stored;
        }
    }
    return 0;
}
