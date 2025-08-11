//
// Created by vikra on 8/5/2025.
//

#include "cell.h"

Cell::Cell(): endpoint(false) {
    color = '.';
    direction = '.';
}

Cell::Cell(char endpoint_color): endpoint(true) {
    color = endpoint_color;
    direction = '.';
}

bool Cell::is_endpoint() const {
    return endpoint;
}

bool Cell::is_filled() const {
    return color != '.' && direction != '.';
}


char Cell::get_color() const {
    return color;
}

char Cell::get_direction() const {
    return direction;
}

void Cell::set_color(char new_color) {
    if (!endpoint) color = new_color;
}


void Cell::set_direction(char new_direction) {
    if (!endpoint) direction = new_direction;
}


void Cell::clear() {
    if (!endpoint) {
        color = '.';
        direction = '.';
    }
}



