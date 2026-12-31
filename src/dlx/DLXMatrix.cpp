#include "DLXMatrix.hpp"
#include <iostream>
#include <stdexcept>

using namespace std;

DLXMatrix::DLXMatrix(int numCols, int numPrimaryCols) : root("ROOT") {
    if (numPrimaryCols == -1) {
        numPrimaryCols = numCols;
    }

    for (int i = 0; i < numCols; ++i) {
        columns.emplace_back("C" + to_string(i));
        ColumnNode* col = &columns.back();

        if (i < numPrimaryCols) {
            col->L = root.L;
            col->R = &root;
            root.L->R = col;
            root.L = col;
        }
    }
}

void DLXMatrix::addRow(int rowID, const vector<int>& colIndices) {
    if (colIndices.empty()) return;

    Node* first = nullptr;
    Node* prev = nullptr;

    for (int colIdx : colIndices) {
        if (colIdx < 0 || colIdx >= static_cast<int>(columns.size())) {
            throw out_of_range("Column index out of range");
        }

        ColumnNode* col = &columns[colIdx];
        nodes.emplace_back(rowID, col);
        Node* newNode = &nodes.back();

        // Link vertically into the column.
        newNode->U = col->U;
        newNode->D = col;
        col->U->D = newNode;
        col->U = newNode;
        col->size++;

        // Link horizontally into the row.
        if (!first) {
            first = newNode;
        } else {
            newNode->L = prev;
            newNode->R = first;
            prev->R = newNode;
            first->L = newNode;
        }
        prev = newNode;
    }
}

void DLXMatrix::printColumnSizes() const {
    for (Node* c = root.R; c != &root; c = c->R) {
        ColumnNode* col = static_cast<ColumnNode*>(c);
        cout << col->name << " (size=" << col->size << ") -> ";
    }
    cout << "ROOT\n";
}

void DLXMatrix::cover(ColumnNode* col) {
    col->R->L = col->L;
    col->L->R = col->R;

    for (Node* i = col->D; i != col; i = i->D) {
        for (Node* j = i->R; j != i; j = j->R) {
            j->D->U = j->U;
            j->U->D = j->D;
            j->C->size--;
        }
    }
}

void DLXMatrix::uncover(ColumnNode* col) {
    for (Node* i = col->U; i != col; i = i->U) {
        for (Node* j = i->L; j != i; j = j->L) {
            j->C->size++;
            j->D->U = j;
            j->U->D = j;
        }
    }

    col->R->L = col;
    col->L->R = col;
}

ColumnNode* DLXMatrix::chooseColumn() const {
    ColumnNode* best = nullptr;
    int minSize = 2147483647;

    for (Node* c = root.R; c != &root; c = c->R) {
        ColumnNode* col = static_cast<ColumnNode*>(c);
        if (col->size < minSize) {
            minSize = col->size;
            best = col;
            if (minSize <= 1) break;
        }
    }
    return best;
}

vector<vector<int>> DLXMatrix::solve(int maxSolutions) {
    solutions.clear();
    currentSolution.clear();
    solutionCount = 0;
    stats = SolveStats{};

    search(maxSolutions, true);
    return solutions;
}

SolveSummary DLXMatrix::solveSummary(int maxSolutions) {
    solutions.clear();
    currentSolution.clear();
    solutionCount = 0;
    stats = SolveStats{};

    search(maxSolutions, false);
    SolveSummary summary;
    summary.solutionsFound = solutionCount;
    if (!solutions.empty()) {
        summary.firstSolution = solutions.front();
    }
    summary.stats = stats;
    return summary;
}

void DLXMatrix::search(int maxSolutions, bool retainAllSolutions) {
    if (root.R == &root) {
        ++solutionCount;
        if (retainAllSolutions || solutions.empty()) {
            solutions.push_back(currentSolution);
        }
        return;
    }

    ColumnNode* col = chooseColumn();
    if (col->size == 0) {
        stats.backtracks++;
        return;
    }

    cover(col);

    for (Node* r = col->D; r != col; r = r->D) {
        stats.guesses++;
        currentSolution.push_back(r->rowID);

        for (Node* j = r->R; j != r; j = j->R) {
            cover(j->C);
        }

        search(maxSolutions, retainAllSolutions);

        currentSolution.pop_back();
        for (Node* j = r->L; j != r; j = j->L) {
            uncover(j->C);
        }

        if (maxSolutions > 0 && solutionCount >= static_cast<size_t>(maxSolutions)) {
            break;
        }
        stats.backtracks++;
    }

    uncover(col);
}