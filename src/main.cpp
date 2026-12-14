#include <exception>
#include <iostream>

#include "services/ConsoleMenu.h"

int main() {
    try {
        System system;
        ConsoleMenu menu(system);
        menu.run();
    } catch (const std::exception& error) {
        std::cerr << "Application error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
