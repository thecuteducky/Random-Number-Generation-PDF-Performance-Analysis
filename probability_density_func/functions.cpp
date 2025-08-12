#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <chrono>
#include <fstream>
#include "header.h"

using namespace std::chrono;

extern std::ofstream csvFile;  // Output file declared elsewhere (in main.cpp)

// Measure time and memory for static int array
void measure_static_int(int n) {
    if (n > 1000) {  // Limit size to avoid overflow
        std::cout << "[Static Int] Skipped for n > 1000\n";
        return;
    }
    auto start = high_resolution_clock::now();  // Start timer

    int arr[1000];  // Static array of fixed size 1000
    for (int i = 0; i < n; ++i) {
        arr[i] = rand() % 100 + 1;  // Fill with random ints from 1 to 100
    }

    auto end = high_resolution_clock::now();  // End timer
    auto duration = duration_cast<milliseconds>(end - start).count();  // Calculate duration

    // Print time and memory used
    std::cout << "[Static Int] Time: " << duration << " ms, "
        << "Memory: " << n * sizeof(int) << " bytes\n";

    // Save data to CSV file
    csvFile << "int,static," << n << "," << duration << "," << n * sizeof(int) << "\n";
}

// Measure time and memory for static float array
void measure_static_float(int n) {
    if (n > 1000) {  // Limit size to avoid overflow
        std::cout << "[Static Float] Skipped for n > 1000\n";
        return;
    }
    auto start = high_resolution_clock::now();  // Start timer

    float arr[1000];  // Static array for floats
    for (int i = 0; i < n; ++i) {
        arr[i] = static_cast<float>(rand()) / RAND_MAX;  // Fill with random float between 0 and 1
    }

    auto end = high_resolution_clock::now();  // End timer
    auto duration = duration_cast<milliseconds>(end - start).count();  // Calculate duration

    // Print results
    std::cout << "[Static Float] Time: " << duration << " ms, "
        << "Memory: " << n * sizeof(float) << " bytes\n";

    // Save results to CSV
    csvFile << "float,static," << n << "," << duration << "," << n * sizeof(float) << "\n";
}

// Measure time and memory for dynamic int array using new[]
void measure_dynamic_int(int n) {
    auto start = high_resolution_clock::now();  // Start timer

    int* arr = new int[n];  // Allocate dynamic array
    for (int i = 0; i < n; ++i) {
        arr[i] = rand() % 100 + 1;  // Fill with random ints
    }

    auto end = high_resolution_clock::now();  // End timer
    delete[] arr;  // Free dynamic memory

    auto duration = duration_cast<milliseconds>(end - start).count();  // Calculate duration

    // Print info
    std::cout << "[Dynamic Int] Time: " << duration << " ms, "
        << "Memory: " << n * sizeof(int) << " bytes\n";

    // Write to CSV
    csvFile << "int,dynamic," << n << "," << duration << "," << n * sizeof(int) << "\n";
}

// Measure time and memory for dynamic float array using new[]
void measure_dynamic_float(int n) {
    auto start = high_resolution_clock::now();  // Start timer

    float* arr = new float[n];  // Allocate dynamic float array
    for (int i = 0; i < n; ++i) {
        arr[i] = static_cast<float>(rand()) / RAND_MAX;  // Random floats 0-1
    }

    auto end = high_resolution_clock::now();  // End timer
    delete[] arr;  // Free memory

    auto duration = duration_cast<milliseconds>(end - start).count();  // Duration

    // Print result
    std::cout << "[Dynamic Float] Time: " << duration << " ms, "
        << "Memory: " << n * sizeof(float) << " bytes\n";

    // Save to CSV
    csvFile << "float,dynamic," << n << "," << duration << "," << n * sizeof(float) << "\n";
}

// Measure time and memory for std::vector of ints
void measure_vector_int(int n) {
    auto start = high_resolution_clock::now();  // Start timer

    std::vector<int> vec(n);  // Create vector with size n
    for (int i = 0; i < n; ++i) {
        vec[i] = rand() % 100 + 1;  // Fill vector with random ints
    }

    auto end = high_resolution_clock::now();  // End timer

    auto duration = duration_cast<milliseconds>(end - start).count();  // Duration

    // Output time and memory used
    std::cout << "[Vector Int] Time: " << duration << " ms, "
        << "Memory: " << n * sizeof(int) << " bytes\n";

    // Write to CSV
    csvFile << "int,vector," << n << "," << duration << "," << n * sizeof(int) << "\n";
}

// Measure time and memory for std::vector of floats
void measure_vector_float(int n) {
    auto start = high_resolution_clock::now();  // Start timer

    std::vector<float> vec(n);  // Vector with n floats
    for (int i = 0; i < n; ++i) {
        vec[i] = static_cast<float>(rand()) / RAND_MAX;  // Random floats 0-1
    }

    auto end = high_resolution_clock::now();  // End timer

    auto duration = duration_cast<milliseconds>(end - start).count();  // Duration

    // Print time and memory info
    std::cout << "[Vector Float] Time: " << duration << " ms, "
        << "Memory: " << n * sizeof(float) << " bytes\n";

    // Save to CSV
    csvFile << "float,vector," << n << "," << duration << "," << n * sizeof(float) << "\n";
}

// Measure time and memory for int array allocated with malloc
void measure_malloc_int(int n) {
    auto start = high_resolution_clock::now();  // Start timer

    int* arr = (int*)malloc(n * sizeof(int));  // Allocate memory using malloc
    if (!arr) {  // Check if allocation succeeded
        std::cerr << "malloc failed\n";
        return;
    }
    for (int i = 0; i < n; ++i) {
        arr[i] = rand() % 100 + 1;  // Fill with random ints
    }

    auto end = high_resolution_clock::now();  // End timer

    free(arr);  // Free memory

    auto duration = duration_cast<milliseconds>(end - start).count();  // Duration

    // Output info
    std::cout << "[Malloc Int] Time: " << duration << " ms, "
        << "Memory: " << n * sizeof(int) << " bytes\n";

    // Write to CSV
    csvFile << "int,malloc," << n << "," << duration << "," << n * sizeof(int) << "\n";
}

// Measure time and memory for float array allocated with malloc
void measure_malloc_float(int n) {
    auto start = high_resolution_clock::now();  // Start timer

    float* arr = (float*)malloc(n * sizeof(float));  // Allocate memory for floats
    if (!arr) {  // Check allocation success
        std::cerr << "malloc failed\n";
        return;
    }
    for (int i = 0; i < n; ++i) {
        arr[i] = static_cast<float>(rand()) / RAND_MAX;  // Random floats 0-1
    }

    auto end = high_resolution_clock::now();  // End timer

    free(arr);  // Free memory

    auto duration = duration_cast<milliseconds>(end - start).count();  // Duration

    // Print result
    std::cout << "[Malloc Float] Time: " << duration << " ms, "
        << "Memory: " << n * sizeof(float) << " bytes\n";

    // Save to CSV
    csvFile << "float,malloc," << n << "," << duration << "," << n * sizeof(float) << "\n";
}
