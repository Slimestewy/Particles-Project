#include "Engine.h"
#include <cstdlib>
using namespace std;

//public functions

Engine::Engine()
{
	m_Window.create(VideoMode::getDesktopMode(), "Particles");
}
void Engine::run()
{
	Clock clock;
	Time dt;

	cout << "Starting Particle unit tests..." << endl;
	Particle p(m_Window, 4, { (int)m_Window.getSize().x / 2, (int)m_Window.getSize().y / 2 });
	p.unitTests();
	cout << "Unit tests complete.  Starting engine..." << endl;

	while (m_Window.isOpen())
	{
		dt = clock.restart();
		float dtAsSeconds = dt.asSeconds();
		input();
		update(dtAsSeconds);
		draw();
	}
}



//private functions

void Engine::input()
{

	Event event;
	while (m_Window.pollEvent(event))
	{
		if (event.type == Event::Closed)
		{
			m_Window.close();
		}
		else if (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape)
		{
			m_Window.close();
		}
		else if (event.type == Event::MouseButtonPressed)
		{
			Vector2i click(event.mouseButton.x, event.mouseButton.y);

			if (event.mouseButton.button == Mouse::Left)
			{
				int count = rand() % 10 + 1;   // 1 to 10
				for (int i = 0; i < count; i++)
				{
					int numPoints = rand() % 26 + 25;
					Particle temp(m_Window, numPoints, click);
					m_particles.push_back(temp);
				}
			}
		}
	}
}



void Engine::update(float dtAsSeconds)
{
	for (auto it = m_particles.begin(); it != m_particles.end();)
	{
		if (it->getTTL() > 0.0)
		{
			it->update(dtAsSeconds);
			it++;
		}
		else
		{
			it = m_particles.erase(it);
		}
	}
}




void Engine::draw()
{
	m_Window.clear();
	for (size_t i = 0; i < m_particles.size(); i++)
	{
		m_Window.draw(m_particles.at(i));
	}
	m_Window.display();
}