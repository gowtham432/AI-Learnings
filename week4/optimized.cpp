#include <iostream>
#include <chrono>
#include <iomanip>

using namespace std;

// Add your calculate function here
double calculate(long long iterations, double param1, double param2) {
    double result = 0.0;
    for (long long i = 0; i < iterations; i++) {
        result += param1 * param2 * i;
    }
    return result;
}

int main() {
    double param1 = 3.14159;
    double param2 = 2.71828;
    
    // Fixed: Use normal number notation (no underscores)
    long long iterations = 100000000;  // 100 million
    
    double result;  // Declare result variable
    
    // Fixed: Add std:: prefix to chrono
    auto start_time = std::chrono::high_resolution_clock::now();
    result = calculate(iterations, param1, param2);
    auto end_time = std::chrono::high_resolution_clock::now();
    
    cout << fixed << setprecision(12) << "Result: " << result << endl;
    cout << "Execution Time: " << std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time).count() / 1000.0 << " ms" << endl;
    
    return 0;
}