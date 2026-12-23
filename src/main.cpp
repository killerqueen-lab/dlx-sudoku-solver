#include "../tests/Test.hpp"
#include <iostream>

using namespace std;

int main() {
    try {
        runUnitTests();
        runBenchmarks();
    } catch (const exception& error) {
        cerr << "Test or benchmark failed: " << error.what() << '\n';
        return 1;
    }
    return 0;
}