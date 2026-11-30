#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 320, 240 }), "SFML View Example");
    window.setFramerateLimit(60);

    // 플레이어를 따라다니는 '카메라' 역할을 할 커스텀 뷰(gameView)를 생성함.
    sf::View gameView(sf::FloatRect({ 0, 0 }, { 320, 240 }));

    // 맵 역할을 할 큰 사각형 (배경)
    sf::RectangleShape map(sf::Vector2f(500.f, 500.f));
    map.setFillColor(sf::Color(255, 0, 0)); //red로 지정함. 디폴트 fill color 는 opaque white임.
    map.setPosition({ -250.f, -250.f }); // 맵의 중앙을 (0, 0)으로 설정

    sf::Texture texture("image.png");
    map.setTexture(&texture);

    // 캐릭터 (플레이어)
    sf::CircleShape player(50.f);
    player.setFillColor(sf::Color::Blue);
    player.setOrigin({ 50.f, 50.f }); // 원의 중심을 기준으로 잡기 위해 원점을 조정
    sf::Vector2f playerPosition(0.f, 0.f);

    // 고정된 GUI (체력 바) 설정
    // GUI는 화면의 좌측 상단에 고정되어야 하므로, 뷰의 영향을 받지 않는 '윈도우 좌표(Default View)'를 기준으로 위치와 크기를 설정함.
    sf::RectangleShape hpBarBackground(sf::Vector2f(200.f, 30.f));
    hpBarBackground.setFillColor(sf::Color(100, 0, 0, 180)); // 반투명 빨간색
    hpBarBackground.setPosition({ 20.f, 20.f }); // 윈도우 좌측 상단 (20, 20)에 고정

    sf::RectangleShape hpBarForeground(sf::Vector2f(150.f, 30.f));
    hpBarForeground.setFillColor(sf::Color::Green);
    hpBarForeground.setPosition({ 20.f, 20.f });

    // 메인 루프
    while (window.isOpen())
    {
        // handle events
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

        }

        // 플레이어 이동 로직 (화살표 키로 이동)
        float speed = 5.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            playerPosition.x -= speed;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            playerPosition.x += speed;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
            playerPosition.y -= speed;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
            playerPosition.y += speed;

        player.setPosition(playerPosition);

        // 커스텀 뷰 업데이트
        // 카메라(gameView)의 중앙을 플레이어의 현재 위치로 이동시킵니다.
        gameView.setCenter(playerPosition);

        // 그리기 시작

        window.clear(sf::Color::Black);

        // 커스텀 뷰를 활성화하고 게임 월드를 그림.
        // gameView에서는 맵과 캐릭터가 플레이어를 따라 움직이는 것처럼 보임.
        window.setView(gameView);
        window.draw(map);
        window.draw(player);

        // 디폴트 뷰를 활성화하고 GUI를 그림.
        // 뷰를 창에 고정된 디폴트 뷰로 전환하여, 이 다음에 그리는 요소들은 카메라 움직임과 관계없이 화면에 고정됨.
        window.setView(window.getDefaultView());

        // 체력 바는 항상 화면의 (20, 20)에 고정되어 나타납니다.
        window.draw(hpBarBackground);
        window.draw(hpBarForeground);

        // 화면에 최종 결과를 표시
        window.display();
    }

    return 0;
}