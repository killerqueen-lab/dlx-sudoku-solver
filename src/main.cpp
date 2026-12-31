#include "../tests/Test.hpp"
#include <iostream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    bool includeNQueens18 = false;
    if (argc == 2 && string(argv[1]) == "--include-n18") {
        includeNQueens18 = true;
    } else if (argc > 1) {
        cerr << "Usage: dlx_sudoku.exe [--include-n18]\n";
        return 2;
    }

    try {
        runUnitTests();
        runBenchmarks(includeNQueens18);
    } catch (const exception& error) {
        cerr << "Test or benchmark failed: " << error.what() << '\n';
        return 1;
    }
    return 0;
}