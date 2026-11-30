#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 400, 200 }), "SFML Sound Spatialization");

    // 사운드 로드
    sf::SoundBuffer buffer;
    if (!buffer.loadFromFile("explosion.wav")) // "explosion.wav" from http://www.wolfensteingoodies.com/archives/olddoom/sounds/dsbarexp.wav
    {
        return -1;
    }

    sf::Sound sound(buffer);
    sf::CircleShape player;
    player.setFillColor(sf::Color::Red);
    player.setRadius(20);
    sf::CircleShape speaker;
    speaker.setFillColor(sf::Color::Green);
    speaker.setPosition({ 10.f, 0.f });
    speaker.setRadius(20);
    // 3D 공간에서의 소리 위치를 설정, 소리를 오른쪽 10미터에 위치
    sound.setPosition({ 10.f, 0.f, 0.f });

    // 리스너를 기준으로 상대적 위치를 사용하지 않음
    sound.setRelativeToListener(false);

    // 최소 거리 설정, 이 거리 안에서는 소리가 최대 볼륨으로 들림
    sound.setMinDistance(5.f);

    // 거리가 멀어짐에 따라 소리가 줄어드는 정도인 감쇠(Attenuation) 계수 설정 (디폴트 1), 값이 클수록 소리가 더 빨리 작아짐.
    sound.setAttenuation(3.f);

    // 리스너의 위치를 설정합니다. 디폴트는 (0, 0, 0)임.
    sf::Listener::setPosition({ 0.f, 0.f, 0.f });

    // 소리 재생
    sound.play();

    // 반복하도록 설정
    sound.setLooping(true);

    // 리스너 위치 얻기
    sf::Vector3f listenerPosition = sf::Listener::getPosition();
    std::cout << "Press left or right arrow keys..." << std::endl;

    while (window.isOpen())
    {
        // handle events
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                // 키보드 입력에 따라 리스너 위치 변경, 왼쪽/오른쪽 화살표 키로 리스너를 좌우로 이동
                if (keyPressed->scancode == sf::Keyboard::Scancode::Left)
                {
                    listenerPosition.x -= 1.f;
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Right)
                {
                    listenerPosition.x += 1.f;
                }
                sf::Listener::setPosition(listenerPosition);

                sf::Vector3f offset = sound.getPosition() - listenerPosition;
                std::cout << "\r pos = (" << listenerPosition.x << ", " << listenerPosition.y << "), dist = " << offset.length() << "    " << std::flush;
            }
        }

        player.setPosition({ listenerPosition.x, listenerPosition.y });
        
        window.clear();
        window.draw(player);
        window.draw(speaker);
        window.display();
    }

    return 0;
}