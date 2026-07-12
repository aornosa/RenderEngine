#include "core/Application.h"

#include <cstdlib>
#include <iostream>
#include <exception>

int main() {
    try
    {
        engine::Application app(1280, 720, "Render Engine", false);
        app.Run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

