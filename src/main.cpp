#include <exception>
#include <iostream>

#include "services/ConsoleMenu.h"
#include "services/FileManager.h"

int main() {
    try {
        System system;
        FileManager files;
        if (!files.loadAll(system)) {
            return 1;
        }

        ConsoleMenu menu(system, std::cin, &files);
        menu.run();
        return files.saveAll(system) ? 0 : 1;
    } catch (const std::exception& error) {
        std::cerr << "Application error: " << error.what() << '\n';
        return 1;
    }
}
