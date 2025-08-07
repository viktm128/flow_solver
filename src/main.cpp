#include <iostream>
#include "board.h"
#include <filesystem>

int main() {
    std::cout << "Current working directory: " << std::filesystem::current_path() << "\n";

    Board b("../levels/examples/example00.txt");
    b.print_grid();
    return 0;
}
