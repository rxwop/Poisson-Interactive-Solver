#pragma once
#include "SFML/Graphics.hpp"

class ScrollBar : public sf::Transformable, public sf::Drawable
{
public:
	ScrollBar();

	// Returns the scroll bar's current value
	double getValue() const { return value; };

	// Sets the value and moves the bar
	void setValue(double newValue);

	// Returns vector size of the total bounding box
	sf::Vector2f getGlobalSize() const;

	// Returns bounding box
	sf::FloatRect getGlobalBounds() const;

	void onDrag(sf::Vector2f globalPos);

private:
	// SFML draw function, allows target to be rendered
	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const
	{
		states.transform *= getTransform();
		states.texture = NULL;

		// Draw both boxes
		target.draw(vertices, states);
		target.draw(dragBox, states);
	}

	// The value of the scroll bar
	double value{ 0 };

	// A gradient bar showing the possible values to pick from
	sf::VertexArray vertices;

	// A box to pick the scroll value
	sf::RectangleShape dragBox;
};

