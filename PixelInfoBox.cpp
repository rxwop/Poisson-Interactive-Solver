#include "PixelInfoBox.h"
#include <sstream>

PixelInfoBox::PixelInfoBox() : value(font, "n/a", 50), coordinates(font, "n/a", 50)
{
	const sf::Color fill{ 255, 255, 255, 100 };
	const sf::Vector2f scale{ 0.01, 0.01 };
	// Make a white outline box of size 1x1
	cursorBox.setSize({ 1, 1 });
	cursorBox.setOutlineThickness(0.1);
	cursorBox.setOutlineColor(fill);
	cursorBox.setFillColor(sf::Color::Transparent);

	font.openFromFile("AlteHaasGroteskRegular.ttf");

	value.setScale(scale);
	value.setFillColor(fill);
	value.setPosition({ 1.0, -1.0 });

	coordinates.setScale(scale);
	coordinates.setFillColor(fill);
	coordinates.setPosition({ 1.0, -1.5 });
}

void PixelInfoBox::setValue(double val)
{
	// Create an output stream to store the string "val"
	std::ostringstream os;
	os << val;

	// Set the text to show that string
	value.setString(os.str());
}

void PixelInfoBox::setCoordinates(unsigned int i, unsigned int j)
{
	// Create an output stream to store the string "val"
	std::ostringstream os;
	os << "(" << i << ", " << j << ")";

	// Set the text to show that string
	coordinates.setString(os.str());
}
