
#include <iostream>
#include "ArrayLib.h"

int main()
{
    int data1[] = {4, -2, 7, 10, 1};
    int data2[] = {5};
    int data3[] = {-4, -8, -1};
    int data4[] = {0, 0, 0};

    int* arrays[] = {data1, data2, data3, data4};
    int sizes[] = {5, 1, 3, 3};

    for (int i = 0; i < 4; i++)
    {
        std::cout << "\nArray " << i + 1 << std::endl;

        std::cout << "Sum: "
                  << array_sum(arrays[i], sizes[i]) << std::endl;

        std::cout << "Minimum: "
                  << array_min(arrays[i], sizes[i]) << std::endl;

        std::cout << "Maximum: "
                  << array_max(arrays[i], sizes[i]) << std::endl;

        std::cout << "Average: "
                  << array_average(arrays[i], sizes[i]) << std::endl;

        std::cout << "Numbers greater than 4: "
                  << count_greater(arrays[i], sizes[i], 4)
                  << std::endl;
    }

    return 0;
}
