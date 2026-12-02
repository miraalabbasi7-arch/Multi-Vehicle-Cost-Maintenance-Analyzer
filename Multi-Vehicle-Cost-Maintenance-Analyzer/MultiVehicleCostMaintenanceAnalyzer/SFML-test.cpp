
#include <SFML/Graphics.hpp>

void testSFMLWindow()
{
    sf::RenderWindow window(
        sf::VideoMode({ 800u, 600u }),
        "My First SFML Window"
    );

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        window.clear(sf::Color(30, 30, 45));
        window.display();
    }
}
