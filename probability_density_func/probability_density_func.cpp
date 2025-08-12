//thecuteducky version 0.0.1
// This program measures the performance of different methods for generating random numbers 
//20/06/2025

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include "header.h"  // Contains measurement functions

std::ofstream csvFile;  // Output file to save results

int main() {
    // Open CSV file and write the header line
    csvFile.open("results.csv");
    csvFile << "Distribution,Method,Size,Time(ms),Memory(bytes)\n";

    // Initialize random seed based on current time
    srand(static_cast<unsigned int>(time(nullptr)));

    // Different sizes of arrays/vectors to test
    int sizes[] = { 1000, 10000, 100000 };

    // Loop through each size and run all tests
    for (int n : sizes) {
        std::cout << "\n=== Size: " << n << " ===\n";

        // Only measure static arrays if size is 1000 or less (fixed size arrays)
        if (n == 1000) {
            measure_static_int(n);
            measure_static_float(n);
        }
        else {
            // Skip static arrays for larger sizes
            std::cout << "[Static Array] Skipped for n > 1000\n";
        }

        // Measure dynamic arrays with int and float types
        measure_dynamic_int(n);
        measure_dynamic_float(n);

        // Measure std::vector with int and float types
        measure_vector_int(n);
        measure_vector_float(n);

        // Measure malloc allocated arrays with int and float types
        measure_malloc_int(n);
        measure_malloc_float(n);
    }

    // Close the CSV file after all measurements are done
    csvFile.close();
    return 0;
}