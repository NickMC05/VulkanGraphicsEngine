#include "first_app.h"
#include <cstdlib>
#include <iostream>
#include <stdexcept>

int main()
{
    FirstApp app{};

    // Run the application
    try
    {
        app.run();
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}