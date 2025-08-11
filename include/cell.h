//
// Created by vikra on 8/5/2025.
//

#ifndef CELL_H
#define CELL_H
#include "position.h"

class Cell {
public:
    Cell();
    Cell(char endpoint_color);

    bool is_endpoint() const;
    bool is_filled() const;
    char get_color() const;
    char get_direction() const;
    void set_color(char new_color);
    void set_direction(char new_direction);
    void clear();

private:
    bool endpoint;  // should never be changed after initialization
    char color;
    char direction;
};

#endif //CELL_H
