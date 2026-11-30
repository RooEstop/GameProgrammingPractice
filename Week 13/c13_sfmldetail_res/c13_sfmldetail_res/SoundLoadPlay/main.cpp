#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>

int main()
{
	//화면 크기, 캡션 이름 설정
	sf::RenderWindow window(sf::VideoMode({ 504, 504 }), "SoundLoadPlay");
	window.setFramerateLimit(60);  //프레임 비율 설정

	sf::Clock clock; //경과 시간을 측정할 수있는 Clock객체 선언

	// 사운드1 준비

	sf::SoundBuffer buffer1;

	// 오디오 파일 읽기
	if (!buffer1.loadFromFile("Alarm01.wav")) // "Alarm01.wav" from C:\Windows\Media
	{
		std::cout << "loadFromFile 에러" << std::endl;
		return 1;
	}

	// 오디오 정보 출력
	std::cout << "Alarm01.wav : " << buffer1.getDuration().asSeconds() << " 초, "
		<< buffer1.getSampleRate() << " samples / 초, "
		<< buffer1.getChannelCount() << " 채널" << std::endl;

	sf::Sound sound1(buffer1);

	// 사운드1 플레이

	sound1.play();

	//소리가 재생되는 동안 루프
	while (sound1.getStatus() == sf::Sound::Status::Playing)
	{
		sleep(sf::milliseconds(100));
		std::cout << "\r재생중 " << sound1.getPlayingOffset().asSeconds() << "    " << std::flush;
	}
	std::cout << "\r재생종료      " << std::endl << std::endl;

	// 사운드2 준비

	sf::SoundBuffer buffer2;

	// 오디오 파일 읽기
	if (!buffer2.loadFromFile("Alarm02.wav")) // "Alarm02.wav" from C:\Windows\Media
	{
		std::cout << "loadFromFile 에러" << std::endl;
		return 1;
	}

	sf::Sound sound2(buffer2);

	float timeElapsed = 0;

	// run the main loop
	while (window.isOpen())
	{
		float time  = clock.getElapsedTime().asSeconds();
		clock.restart();

		timeElapsed += time;

		// handle events
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
		}

		// 5초 주기로 사운드2 플레이
		if (timeElapsed >  5)
		{
			sound2.play();
			timeElapsed = 0;
		}

		// 배경화면을 흰색으로 clear
		window.clear(sf::Color::White);

		// 프레임을 스크린에 출력
		window.display();
	}

	return 0;
}
