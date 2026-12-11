#include "Person.h"

#include <iostream>

int main() {
    std::cout << "Enter first name, surname, three homework marks and an exam mark (1-10):\n";
    Person student;
    if (!(std::cin >> student)) {
        std::cerr << "Invalid or incomplete student record.\n";
        return 1;
    }
    std::cout << student << '\n';
}
