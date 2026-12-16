
#include <iostream>
#include <windows.h>

using namespace std;

int main()
{
    // Load Statistics.dll
    HMODULE library = LoadLibraryA("Statistics.dll");

    if (library == nullptr)
    {
        cout << "Cannot load Statistics.dll" << endl;
        return 1;
    }

    // Get function addresses
    using SumFunc = int (*)(const int*, int);
    using AverageFunc = double (*)(const int*, int);
    using CountFunc = int (*)(const int*, int);
    using VersionFunc = const char* (*)();

    SumFunc stats_sum =
        reinterpret_cast<SumFunc>(GetProcAddress(library, "stats_sum"));

    AverageFunc stats_average =
        reinterpret_cast<AverageFunc>(GetProcAddress(library, "stats_average"));

    CountFunc stats_count_positive =
        reinterpret_cast<CountFunc>(GetProcAddress(library, "stats_count_positive"));

    CountFunc stats_count_negative =
        reinterpret_cast<CountFunc>(GetProcAddress(library, "stats_count_negative"));

    VersionFunc stats_version =
        reinterpret_cast<VersionFunc>(GetProcAddress(library, "stats_version"));

    // Check functions
    if (!stats_sum || !stats_average ||
        !stats_count_positive || !stats_count_negative ||
        !stats_version)
    {
        cout << "Cannot find DLL functions" << endl;
        FreeLibrary(library);
        return 1;
    }

    // Create array
    int values[] = {12, -4, 0, 7, -9, 15, 3, -1, 8, 0};
    int size = sizeof(values) / sizeof(values[0]);

    cout << "Array: ";

    for (int i = 0; i < size; i++)
    {
        cout << values[i] << " ";
    }

    cout << endl;

    // Display results
    cout << "Sum: " << stats_sum(values, size) << endl;
    cout << "Average: " << stats_average(values, size) << endl;

    cout << "Positive numbers: "
         << stats_count_positive(values, size) << endl;

    cout << "Negative numbers: "
         << stats_count_negative(values, size) << endl;

    cout << "Library version: " << stats_version() << endl;

    // Release DLL
    FreeLibrary(library);

    cout << "DLL unloaded successfully!" << endl;

    return 0;
}
