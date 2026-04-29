#include <SFML/Graphics.hpp>
#include "spaceObject.h"
#include "constants.h"

int main() {
	// create graphics window
	sf::RenderWindow window(
		sf::VideoMode({SCREEN_WIDTH, SCREEN_HEIGHT}),
		"Polygon 2: Polygon Harder",
		sf::Style::Titlebar | sf::Style::Close
	);
	window.setFramerateLimit(60);
	
	SpaceObject asteroid = SpaceObject(ASTEROID, {100, 100}, {.3, .7}, 20, 60);
	SpaceObject ship = SpaceObject(SHIP, {200, 200}, {0, 0}, 0, 90);
	
	while(window.isOpen()) {
		while(const std::optional event = window.pollEvent()) {
			// the game can be closed by clicking the X or pressing esc
			if(event -> is<sf::Event::Closed>() || (event -> is<sf::Event::KeyPressed>() && event -> getIf<sf::Event::KeyPressed>() -> code == sf::Keyboard::Key::Escape)) {
				window.close();
			}
			
			// zeros out velocity of ship when down arrow or s is pressed
			if(event -> is<sf::Event::KeyPressed>() && (event -> getIf<sf::Event::KeyPressed>() -> code == sf::Keyboard::Key::Down || event -> getIf<sf::Event::KeyPressed>() -> code == sf::Keyboard::Key::S)) {
				ship.setVelocity(0, 0);
			}
			
			// zeros out velocity of asteroid when k is pressed
			if(event -> is<sf::Event::KeyPressed>() && event -> getIf<sf::Event::KeyPressed>() -> code == sf::Keyboard::Key::K) {
				asteroid.setVelocity(0, 0);
			}
		}
		
		// rotates the ship left while left arrow or a is held
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
			ship.changeAngle(-STEERING_SPEED);
		}
		
		// rotates the ship right while right arrow or d is held
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
			ship.changeAngle(STEERING_SPEED);
		}
		
		// activates thrusters while up arrow or w is held
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
			ship.applyThrust();
		}
		
		// rotates the asteroid left while j is held
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::J)) {
			asteroid.changeAngle(-STEERING_SPEED);
		}
		
		// rotates the asteroid right while l is held
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::L)) {
			asteroid.changeAngle(STEERING_SPEED);
		}
		
		// the asteroid somehow accelerates while i is held
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::I)) {
			asteroid.applyThrust();
		}
		
		asteroid.updatePosition();
		ship.updatePosition();
		
		window.clear();
		asteroid.draw(window);
		ship.draw(window);
		window.display();
	}

	return 0;
}