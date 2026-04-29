#ifndef SPACE_OBJECT_H
#define SPACE_OBJECT_H

struct Point {
	double x;
	double y;
};

enum SpaceObjType {SHIP, ASTEROID, PHOTON_TORPEDO}; 

class SpaceObject {
	public:
		/*
		sets attributes to default values
		type     = ASTEROID
		radius   = 20
		location = {0, 0}
		velocity = {0, 0}
		angle    = 0
		*/
		SpaceObject();
		
		/*
		sets attributes to specified values
		@param   type                           type of object (SHIP, ASTEROID, or PHOTON_TORPEDO)
		@param   location {double x, double y}  must be greater than or equal to 0 and less than or equal to SCREEN_HEIGHT
		@param   velocity {double x, double y}  doesn't make sense if x or y is excessivly high
		@param   radius                         greater than 0 and less than half of the SCREEN_HEIGHT
		@param   angle                          if less than 0, adds 360 until it is   if greater than or equal to 360, subtracts 360 until it isn't
		*/
		SpaceObject(SpaceObjType type, Point location, Point velocity, double radius, double angle);
		
		/*
		sets asteroid location
		if locationX or locationY is less than 0 or greater than SCREEN_HEIGHT, adjusts them accordingly
		@param   locationX
		@param   locationY
		*/
		void setLocation(double locationX, double locationY);
		
		/*
		sets asteroid velocity
		@param   velocityX
		@param   velocityY
		*/
		void setVelocity(double velocityX, double velocityY);
		
		/*
		sets asteroid radius
		radius must be positive and less than or equal to half of SCREEN_HEIGHT
		@param   radius
		@return  true or false based on if radius is valid
		*/
		bool setRadius(double radius);
		
		/*
		sets asteroid angle (degrees)
		if radius is greater than or equal to 360, subtracts 360 until it is less than 360
		if radius is less than 0, adds 360 until it is greater than or equal to 0
		@param   degrees
		*/
		void setAngle(double degrees);
		
		/*
		changes asteroid angle (degrees)
		add/subtracts from angle (adds/subtracts based on if degrees is positive or negative)
		@param   degrees
		*/
		void changeAngle(double degrees);
		
		/*
		returns asteroid location
		@return  {double x, double y}  location
		*/
		Point getLocation() const;
		
		/*
		returns asteroid velocity
		@return  {double x, double y}  velocity
		*/
		Point getVelocity() const;
		
		/*
		returns asteroid radius
		@return  radius
		*/
		double getRadius() const;
		
		/*
		returns asteroid angle (in degrees)
		@return  angle (degrees)
		*/
		double getAngle() const;
		
		/*
		returns type of object
		@return  type
		*/
		SpaceObjType getType() const;
		
		/*
		modifies the position based on the velocity
		*/
		void updatePosition();
		
		/*
		does math to activate the thrusters
		*/
		void applyThrust();
		
		/*
		does math to slightly slow down the ship to emulate friction
		*/
		void applyFriction();
		
		/*
		Draws the SpaceObject on the given window
		@param   window  the window on which we’ll draw the space object
		*/
		void draw(sf::RenderWindow& window);
		
		/*
		outputs variables to the console (for testing)
		*/
		void dumpData() const;
		
	private: 
		SpaceObjType type; // type of object
		Point location;   // current location (x, y)
		Point velocity;  // current velocity (in pixels/frame)
		double radius;  // gross radius of object (for collision detection)
		double angle;  // angle object is facing (in degrees)
		
		/*
		Draws the SpaceObject on the given window as an asteroid
		@param   window  the window on which we’ll draw the asteroid
		*/
		void drawAsteroid(sf::RenderWindow& window);

		/*
		Draws the SpaceObject on the given window as a ship
		@param   window  the window on which we’ll draw the ship
		*/
		void drawShip(sf::RenderWindow& window);
};

#endif // SPACE_OBJECT_H