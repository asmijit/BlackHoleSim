#include "Application.hpp"
#include <iostream>

int Application::run()
{
    std::cout<<"Black Hole Simulator starting..."<<"\n";
    m_window.create();

    while(!m_window.shouldClose())
    {
        m_renderer.render();
        m_window.update();
    }

    std::cout<<"Application is shutting down..."<<"\n";
    m_window.destroy();
    return 0;
}
