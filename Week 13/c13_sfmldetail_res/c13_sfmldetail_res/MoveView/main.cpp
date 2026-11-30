#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800u, 600u }), "MyApp");
    window.setFramerateLimit(60);

    // 월드에 오브젝트 배치

    sf::RectangleShape redBox({ 100.f, 100.f });
    redBox.setFillColor(sf::Color::Red);
    redBox.setPosition({ 200.f, 200.f });

    sf::RectangleShape greenBox({ 100.f, 100.f });
    greenBox.setFillColor(sf::Color::Green);
    greenBox.setPosition({ 450.f, 450.f });

    sf::RectangleShape blueBox({ 100.f, 100.f });
    blueBox.setFillColor(sf::Color::Blue);
    blueBox.setPosition({ 700.f, 700.f });

    // 뷰 생성
    sf::View camera({ 500.f, 500.f }, { 800.f, 600.f });

    sf::Clock clock;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        // 키보드 입력 처리

        float deltaTime = clock.restart().asSeconds();
        float cameraSpeed = 500.f;

        sf::Vector2f movement{ 0.f, 0.f };
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            movement.x -= cameraSpeed * deltaTime;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            movement.x += cameraSpeed * deltaTime;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            movement.y -= cameraSpeed * deltaTime;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            movement.y += cameraSpeed * deltaTime;
        }
        camera.move(movement);

        // 렌더링

        window.clear(sf::Color::White);

        window.setView(camera);

        window.draw(redBox);
        window.draw(greenBox);
        window.draw(blueBox);

        window.display();
    }
}