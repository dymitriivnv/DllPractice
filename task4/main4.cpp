#include <windows.h>
#include <iostream>
#include <limits>

using RectangleAreaFunc = double (*)(double, double);
using CircleAreaFunc = double (*)(double);

// Reads a non-negative number; reports invalid input and asks again
bool readValue(const char* prompt, double& value)
{
    while (true)
    {
        std::cout << prompt;

        if (std::cin >> value)
        {
            if (value >= 0)
                return true;

            std::cout << "Error: value cannot be negative!" << std::endl;
        }
        else
        {
            if (std::cin.eof())
                return false;

            std::cout << "Error: enter a number!" << std::endl;
            std::cin.clear();
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main()
{
    HMODULE dll = LoadLibraryA("Geometry.dll");

    if (dll == nullptr)
    {
        if (GetLastError() == ERROR_MOD_NOT_FOUND)
            std::cout << "Error: Geometry.dll not found!" << std::endl;
        else
            std::cout << "Error: Cannot load Geometry.dll" << std::endl;
        return 1;
    }

    auto rectangle_area = reinterpret_cast<RectangleAreaFunc>(
        GetProcAddress(dll, "rectangle_area"));
    auto circle_area = reinterpret_cast<CircleAreaFunc>(
        GetProcAddress(dll, "circle_area"));

    if (rectangle_area == nullptr || circle_area == nullptr)
    {
        std::cout << "Error: Cannot find functions!" << std::endl;
        FreeLibrary(dll);
        return 1;
    }

    while (true)
    {
        std::cout << "\n=== GEOMETRY CALCULATOR ===" << std::endl;
        std::cout << "1 - Rectangle" << std::endl;
        std::cout << "2 - Circle" << std::endl;
        std::cout << "0 - Exit" << std::endl;

        double choice, width, height, radius;

        if (!readValue("Choose figure: ", choice) || choice == 0)
            break;

        if (choice == 1)
        {
            if (!readValue("Rectangle width: ", width) ||
                !readValue("Rectangle height: ", height))
                break;

            std::cout << "Rectangle area: "
                      << rectangle_area(width, height) << std::endl;
        }
        else if (choice == 2)
        {
            if (!readValue("Circle radius: ", radius))
                break;

            std::cout << "Circle area: " << circle_area(radius) << std::endl;
        }
        else
        {
            std::cout << "Error: unknown menu item!" << std::endl;
        }
    }

    FreeLibrary(dll);
    std::cout << "DLL unloaded successfully!" << std::endl;

    return 0;
}