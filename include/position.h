//
// Created by vikra on 8/6/2025.
//

#ifndef POSITION_H
#define POSITION_H

#pragma once

#include <cstddef>

struct Position {
    size_t row;
    size_t col;

    Position() : row(0), col(0) {}  // default constructor
    Position(size_t r, size_t c) : row(r), col(c) {}

    bool operator==(const Position& other) const {
        return row == other.row && col == other.col;
    }

    bool operator!=(const Position& other) const {
        return !(*this == other);
    }

};


#endif //POSITION_H
