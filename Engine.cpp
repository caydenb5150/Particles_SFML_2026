#include "Engine.h"

using namespace sf;
using namespace std;

Engine::Engine()
{
	m_Window.create(VideoMode::getDesktopMode(), "Particles", Style::Default);
}

void Engine::run()
{
	Clock clock;

	cout << "Starting Particle unit tests..." << endl;
	Particle p(m_Window, 4, { (int)m_Window.getSize().x / 2, (int)m_Window.getSize().y / 2 });
	p.unitTests();
	cout << "Unit tests complete.  Starting engine..." << endl;

	while (m_Window.isOpen())

	{
		Time time = clock.restart();

		Event event;

		///Input

		while (m_Window.pollEvent(event))
		{
			if (Keyboard::isKeyPressed(Keyboard::Escape))

			{

				m_Window.close();

			}

			if (event.type == Event::MouseButtonPressed)
			{
				Vector2i mousepos = Mouse::getPosition(m_Window);

				if (event.mouseButton.button == Mouse::Left)
				{
					for (int i = 0; i < 5; i++)
					{
						Particle p(m_Window, rand() % (50 - 25 + 1) + 25, mousepos);
						m_particles.push_back(p);
					}
				}
			}
		}

		///Update

		float dt = time.asSeconds();

		for (auto it = m_particles.begin(); it != m_particles.end(); )
		{
			if (it -> getTTL() > 0.0)
			{
				it -> update(dt);
				++it;
			}
			else
			{
				it = m_particles.erase(it);
			}
		}

		///Draw

		m_Window.clear();
		for (size_t i = 0; i < m_particles.size(); i++)
		{
			m_Window.draw(m_particles.at(i));
		}

		//window.draw(...);

		m_Window.display();

	}
}

