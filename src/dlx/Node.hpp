#pragma once
#include <string>
using namespace std;

struct ColumnNode;

struct Node {
     Node *L, *R, *U, *D;
     ColumnNode* C;
     int rowID;

     Node (int rID = -1, ColumnNode* col = nullptr) : L(this), R(this), U(this), D(this), C(col), rowID(rID) {}
};

struct ColumnNode : public Node {
     int size;
     string name;

     ColumnNode(const string& colName = "") : Node(-1, this), size(0), name(colName) {}
};


