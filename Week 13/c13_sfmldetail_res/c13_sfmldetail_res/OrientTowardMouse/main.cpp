#include <SFML/Graphics.hpp>
#include <iostream>
#include <math.h>

float getAngle(float x1, float y1, float x2, float y2)
{
	// (x1,y1)은 물체의 회전 중심, (x2,y2)은 현재의 마우스 위치.

	sf::Vector2f up(0, 1);
	sf::Vector2f p0(x1, y1);
	sf::Vector2f p1(x2, y2);
	sf::Vector2f q = p1 - p0;

	float q_length = sqrtf(q.x * q.x + q.y * q.y);

	q.x /= q_length;
	q.y /= q_length;

	float scalar_product = q.y;

	float angle = acos(scalar_product) * 180.0f / 3.1415f;

	if (x2 - x1 < 0.0f)
		return angle;
	else
		return -angle;
}

int main(int argc, char* argv[])
{
	unsigned int SCR_WIDTH = 640;
	unsigned int SCR_HEIGHT = 480;

	sf::RenderWindow window;
	window.create(sf::VideoMode({ SCR_WIDTH, SCR_HEIGHT }), "MyProj");

	sf::ConvexShape triangle;
	triangle.setPointCount(3);
	triangle.setPoint(0, sf::Vector2f(0, 0));
	triangle.setPoint(1, sf::Vector2f(20, 50));
	triangle.setPoint(2, sf::Vector2f(40, 0));
	triangle.setOrigin({ 20, 20 });
	triangle.setPosition({ SCR_WIDTH / 2.f, SCR_HEIGHT / 2.f });

	float angle = 0.0f;
	float rotation = 0.0f;

	while (window.isOpen())
	{

		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}

		}

		window.clear(sf::Color(0x6e, 0x82, 0x8e, 0xff));

		{
			sf::Vector2i m_pos_new = sf::Mouse::getPosition(window);
			angle = getAngle(triangle.getPosition().x, triangle.getPosition().y, (float)m_pos_new.x, (float)m_pos_new.y);
			triangle.setRotation(sf::degrees(angle));
		}

		window.draw(triangle);
		window.display();
	}

	return 0;
}