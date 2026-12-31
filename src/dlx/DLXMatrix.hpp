#pragma once
#include "Node.hpp"
#include <deque>
#include <vector>
#include <string>

using namespace std;

struct SolveStats {
    long long guesses = 0;    // Number of candidate rows selected for branching.
    long long backtracks = 0; // Number of search branches rolled back after recursion.
};

struct SolveSummary {
    size_t solutionsFound = 0;
    vector<int> firstSolution;
    SolveStats stats;
};

class DLXMatrix {
public:
    ColumnNode root;

    DLXMatrix(int numCols, int numPrimaryCols = -1);
    void addRow(int rowID, const vector<int>& colIndices);
    void printColumnSizes() const;

    vector<vector<int>> solve(int maxSolutions = 1);
    SolveSummary solveSummary(int maxSolutions = 0);
    SolveStats getStats() const { return stats; }

private:
    deque<ColumnNode> columns;
    deque<Node> nodes;

    vector<int> currentSolution;
    vector<vector<int>> solutions;
    size_t solutionCount = 0;
    SolveStats stats;

    void cover(ColumnNode* col);
    void uncover(ColumnNode* col);
    ColumnNode* chooseColumn() const;
    void search(int maxSolutions, bool retainAllSolutions);
};