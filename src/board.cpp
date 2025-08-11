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


Board::Board(const std::string& filename)
    : rows(0), cols(0)
{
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

        // read endpoints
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
      for (const auto& row : grid) {
          for (auto cell : row) {
              cout << cell.get_color() << " ";
          }
          cout << endl;
      }
}



Cell Board::get_cell(Position pos) const {
    return grid[pos.row][pos.col];
}

bool Board::is_valid() const {
    // ensure all points are visited along a path
    size_t visited = 0;

    // iterate over each color path
    for (const auto& [color, endpoint_pair] : endpoints) {
        const auto& [start, end] = endpoint_pair;

        // do I need to validate whether start and end are actually endpoints?
        if (!(get_cell(start).is_endpoint() && get_cell(end).is_endpoint())) return false;
        if (!(get_cell(start).get_color() == color && get_cell(end).get_color() == color)) return false;

        // count the start point as visited
        visited++;

        // check path
        Position p = start;
        do {
            if (!get_cell(p).is_filled()) return false;
            if (get_cell(p).get_color() != color) return false;
            p = get_next(p);
            // count the next cell as visited
            visited++;
        }
        while (p != end);
    }

    if (visited != rows * cols) return false;

    return true;
}


Position Board::get_next(Position pos) const {
    // assumes cell at pos has a direction
    switch(get_cell(pos).get_direction()) {
        case 'N':
            if (pos.row > 0) return {pos.row - 1, pos.col};
        case 'S':
            if (pos.row < rows - 1) return {pos.row + 1, pos.col};
        case 'W':
            if (pos.col > 0) return {pos.row, pos.col - 1};
        case 'E':
            if (pos.col < cols - 1) return {pos.row, pos.col + 1};
        default:
            throw std::runtime_error(
                std::string("Illegal direction: ") + std::to_string(get_cell(pos).get_direction()) +
                "Position = (" + std::to_string(pos.row) + "," + std::to_string(pos.col) + ")."
            );
    }
}

