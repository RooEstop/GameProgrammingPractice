#include <SFML/Graphics.hpp>

class MovingBall : public sf::Drawable
{
public:
    MovingBall(float radius)
    {
        m_shape.setRadius(radius);
        m_shape.setFillColor(sf::Color::Green);
        m_pos = { 0,0 };
        m_agetime = sf::Time::Zero;
    }

    void update(sf::Time elapsed)
    {
        m_agetime += elapsed;

        m_pos.x = 512.0f * (m_agetime.asSeconds() / m_lifetime.asSeconds());
        m_shape.setPosition(m_pos); // CircleShape의 위치를 직접 수정함.

        if (m_agetime >= m_lifetime)
            m_agetime = sf::Time::Zero;
    }

private:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override
    {
        // draw the shape
        target.draw(m_shape, states);
    }

    sf::Time        m_lifetime{ sf::seconds(1) };
    sf::CircleShape m_shape;
    sf::Vector2f    m_pos;
    sf::Time        m_agetime;

};

int main()
{
    // create the window
    sf::RenderWindow window(sf::VideoMode({ 512, 256 }), "MovingBall");

    // create the particle system
    MovingBall ball(20);

    // create a clock to track the elapsed time
    sf::Clock clock;

    // run the main loop
    while (window.isOpen())
    {
        // handle events
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // update it
        sf::Time elapsed = clock.restart();
        ball.update(elapsed);

        // draw it
        window.clear();
        window.draw(ball);
        window.display();
    }
}