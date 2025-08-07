//
// Created by vikra on 8/5/2025.
//

#ifndef BOARD_H
#define BOARD_H

#include "cell.h"
#include "position.h"
#include <vector>
#include <unordered_map>
#include <string>

using namespace std;

class Board {
public:
    Board(string filename);
    void read_file(string filename);
    void print_grid() const;


private:
    size_t rows;
    size_t cols;
    unordered_map<char, pair<Position, Position> > endpoints;
    vector<vector<Cell> > grid;
    string level_name;
};

#endif //BOARD_H
