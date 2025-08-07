//
// Created by vikra on 8/6/2025.
//
#include "board.h"
#include "position.h"
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_set>


Board::Board(std::string filename) {
    read_file(filename);
}

void Board::read_file(std::string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("File could not be opened: " + filename);
    }

    // get level name
    std::getline(file, level_name);

    // get rows and cols
    file >> rows >> cols;
    if (rows <= 0 || cols <= 0) {
        throw std::runtime_error(
          std::string("Board size must be greater than zero.") +
          "Rows = " + std::to_string(rows) + " | Cols = " + std::to_string(cols));
    }

    grid.resize(rows, std::vector<Cell>(cols));

    // clear endline
    std::string line;
    std::getline(file, line);


    std::unordered_set<char> color_set;
    while (getline(file, line)) {
        std::istringstream iss(line);
        char c;
        size_t r1, c1, r2, c2;

        // read endponts
        iss >> c >> r1 >> c1 >> r2 >> c2;

        // validate no duplicate colors
        if (color_set.find(c) != color_set.end()) {
            throw std::runtime_error("File should not have multiple paths of the same color: " + std::to_string(c));
        }
        color_set.insert(c);

        // validate legitimate positions
        if (0 > r1 || r1 >= rows || 0 > c1 || c1 >= cols ||
            0 > r2 || r2 >= rows || 0 > c2 || c2 >= cols) {
            throw std::runtime_error("Illegal board coordinates in color: " + std::to_string(c));
        }

        // validate board is indeed empty there
        Position p1(r1, c1);
        Position p2(r2, c2);
        if (grid[r1][c1].is_endpoint() || grid[r2][c2].is_endpoint()) {
            throw std::runtime_error(
                std::string("Multiple colors with endpoints at (") +
                std::to_string(r1) + ", " + std::to_string(c1) + "). Colors = " +
                c + " | " + std::to_string(grid[r1][c2].get_color())
            );
        }

        // add to board
        grid[r1][c1] = Cell(c);
        grid[r2][c2] = Cell(c);
        endpoints[c] = pair(p1, p2);
    }

}

void Board::print_grid() const {
      std::cout << level_name << endl;
      for (auto row : grid) {
          for (auto cell : row) {
              cout << cell.get_color() << " ";
          }
          cout << endl;
      }
}

