
#include <iostream>
#include "MathLib2.h"

int main()
{
    int choice;
    double a, b;

    do
    {
        std::cout << "\n=== CALCULATOR ===" << std::endl;
        std::cout << "1 - Addition" << std::endl;
        std::cout << "2 - Subtraction" << std::endl;
        std::cout << "3 - Multiplication" << std::endl;
        std::cout << "4 - Division" << std::endl;
        std::cout << "5 - Modulo" << std::endl;
        std::cout << "0 - Exit" << std::endl;

        std::cout << "Choose operation: ";
        std::cin >> choice;

        if (choice >= 1 && choice <= 5)
        {
            std::cout << "Enter first number: ";
            std::cin >> a;

            std::cout << "Enter second number: ";
            std::cin >> b;

            switch (choice)
            {
                case 1:
                    std::cout << "Result: "
                              << add((int)a, (int)b) << std::endl;
                    break;

                case 2:
                    std::cout << "Result: "
                              << subtract((int)a, (int)b) << std::endl;
                    break;

                case 3:
                    std::cout << "Result: "
                              << multiply((int)a, (int)b) << std::endl;
                    break;

                case 4:
                    if (b == 0)
                        std::cout << "Error: Division by zero!" << std::endl;
                    else
                        std::cout << "Result: " << divide(a, b) << std::endl;
                    break;

                case 5:
                    if (b == 0)
                        std::cout << "Error: Division by zero!" << std::endl;
                    else
                        std::cout << "Result: "
                                  << modulo((int)a, (int)b) << std::endl;
                    break;
            }
        }
        else if (choice != 0)
        {
            std::cout << "Invalid choice!" << std::endl;
        }

    } while (choice != 0);

    return 0;
}
