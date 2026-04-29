#include <iostream>
#include <SFML/Graphics.hpp>
#include <cmath>
#include "spaceObject.h"
#include "constants.h"

SpaceObject::SpaceObject() {
	type = ASTEROID;
	radius = 20;
	location = {SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2};
	velocity = {0, 0};
	angle = 0;
}

SpaceObject::SpaceObject(SpaceObjType type, Point location, Point velocity, double radius, double angle) {
	SpaceObject();
	this -> type = type;
	setRadius(radius);
	setLocation(location.x, location.y);
	setVelocity(velocity.x, velocity.y);
	setAngle(angle);
}

void SpaceObject::setLocation(double locationX, double locationY) {
	// might want to change these ifs to whiles
	if(locationX < 0) {
		locationX += SCREEN_WIDTH;
	} else if(locationX > SCREEN_WIDTH - 1) {
		locationX -= SCREEN_WIDTH;
	}
	if(locationY < 0) {
		locationY += SCREEN_HEIGHT;
	} else if(locationY > SCREEN_HEIGHT - 1) {
		locationY -= SCREEN_HEIGHT;
	}
	
	location.x = locationX;
	location.y = locationY;
}

void SpaceObject::setVelocity(double velocityX, double velocityY) {
	velocity.x = velocityX;
	velocity.y = velocityY;
}

bool SpaceObject::setRadius(double radius) {
	if(radius <= 0 || radius > SCREEN_HEIGHT / 2) {
		return false;
	}
	this -> radius = radius;
	return true;
}

void SpaceObject::setAngle(double degrees) {
	while(degrees >= 360) {
		degrees -= 360;
	}
	while(degrees < 0) {
		degrees += 360;
	}
	angle = degrees;
}

void SpaceObject::changeAngle(double degrees) {
	setAngle(getAngle() + degrees);
}

Point SpaceObject::getLocation() const {
	return location;
}

Point SpaceObject::getVelocity() const {
	return velocity;
}

double SpaceObject::getRadius() const {
	return radius;
}

double SpaceObject::getAngle() const {
	return angle;
}

SpaceObjType SpaceObject::getType() const {
	return type;
}

void SpaceObject::updatePosition() {
	setLocation(location.x + velocity.x, location.y + velocity.y);
	if(type == SHIP) {
		applyFriction();
	}
}

void SpaceObject::applyThrust() {
  double forceX = cos((angle - 90) * PI / 180) * ACCELERATION;
  double forceY = sin((angle - 90) * PI / 180) * ACCELERATION;
	// I want to add a speed limit but can't quite get it to work
	velocity.x += forceX; 
	velocity.y += forceY;
}

void SpaceObject::applyFriction() {
	velocity.x *= DECCELERATION;
	velocity.y *= DECCELERATION;
}

void SpaceObject::draw(sf::RenderWindow& window) {
	if(type == SHIP) {
		drawShip(window);
	} else if (type == ASTEROID) {
		drawAsteroid(window);
	}
}

void SpaceObject::dumpData() const {
	std::cout << "location: (" << location.x << ", " << location.y << ")\nvelocity: (" << velocity.x << ", " << velocity.y << ")\nradius: " << radius << "\nangle: " << angle;
}
	
SpaceObjType type; // type of object
Point location;   // current location (x, y)
Point velocity;  // current velocity (in pixels/frame)
double radius;  // gross radius of object (for collision detection)
double angle;  // angle object is facing (in degrees)

void SpaceObject::drawAsteroid(sf::RenderWindow& window) {
	// Configure a graphics object to be used for drawing our object.
	int points = 7;
	sf::CircleShape shape(radius, points);
	
	sf::Vector2f midpoint(radius, radius);
	shape.setOrigin(midpoint);
	
	shape.setFillColor(sf::Color(0, 0, 0)); 
	shape.setOutlineThickness(1);
	shape.setOutlineColor(sf::Color(255, 255, 255));
	
	// apply our object position to the graphics object and draw it
	shape.setPosition(sf::Vector2f(location.x, location.y));
	shape.setRotation(sf::degrees(angle));
	window.draw(shape);
	
	// Note:
	// If asteroid is near the edge (within a radius) then we should draw it again on the other side of the screen so the part off the edge shows up immediately on the other edge.
	// Code to do that should be added here.
	Point temp = {location.x, location.y};
	
	if(location.x < radius) {
		temp.x = radius + SCREEN_WIDTH;
	} else if(location.x > SCREEN_WIDTH - 1 - radius) {
		temp.x = radius - SCREEN_WIDTH;
	}
	if(location.y < radius) {
		temp.y = radius + SCREEN_HEIGHT;
	} else if(location.y > SCREEN_HEIGHT - 1 - radius) {
		temp.y = radius - SCREEN_HEIGHT;
	}
	
	shape.setPosition(sf::Vector2f(temp.x, temp.y));
	window.draw(shape);
}

void SpaceObject::drawShip(sf::RenderWindow& window) {
	// draw ship
	sf::ConvexShape shipShape;
	shipShape.setPointCount(5);
	shipShape.setPoint(0, sf::Vector2f(10, 0));
	shipShape.setPoint(1, sf::Vector2f(0, 25));
	shipShape.setPoint(2, sf::Vector2f(3, 17.5));
	shipShape.setPoint(3, sf::Vector2f(17, 17.5));
	shipShape.setPoint(4, sf::Vector2f(20, 25));
	
	sf::Vector2f midpoint(10, 14.5);
	shipShape.setOrigin(midpoint);
	
	shipShape.setFillColor(sf::Color(0, 0, 0));
	shipShape.setOutlineThickness(1);
	shipShape.setOutlineColor(sf::Color(255, 255, 255));
	
	shipShape.setPosition(sf::Vector2f(location.x, location.y));
	shipShape.setRotation(sf::degrees(angle));
	
	window.draw(shipShape);
	
	Point temp = {location.x, location.y};
	double radius = 14.5; // if you were to draw a circle around the ship, 14.5 would be its radius
	
	if(location.x < radius) {
		temp.x = radius + SCREEN_WIDTH;
	} else if(location.x > SCREEN_WIDTH - 1 - radius) {
		temp.x = radius - SCREEN_WIDTH;
	}
	if(location.y < radius) {
		temp.y = radius + SCREEN_HEIGHT;
	} else if(location.y > SCREEN_HEIGHT - 1 - radius) {
		temp.y = radius - SCREEN_HEIGHT;
	}
	
	shipShape.setPosition(sf::Vector2f(temp.x, temp.y));
	window.draw(shipShape);
}