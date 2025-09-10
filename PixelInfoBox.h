#pragma once
#include <SFML/Graphics.hpp>

// Grouping together a box and text, this is a compound shape
// Used for PixelGrid cursor info
class PixelInfoBox : public sf::Transformable, public sf::Drawable
{
public:
	// Default constructor
	PixelInfoBox();

	void setValue(double val);

	void setCoordinates(unsigned int i, unsigned int j);

private:
	// SFML draw function, allows target to be rendered
	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const
	{
		states.transform *= getTransform();
		states.texture = NULL;

		target.draw(cursorBox, states);
		target.draw(coordinates, states);
		target.draw(value, states);
	}


	// Rectangle shape that outlines a pixel
	sf::RectangleShape cursorBox;

	// Text displaying the pixel coordinates (i, j)
	sf::Text coordinates;

	// Text displaying the pixel value
	sf::Text value;

	// Font used
	sf::Font font;
};
