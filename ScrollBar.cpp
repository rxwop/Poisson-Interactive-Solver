#include "ScrollBar.h"
#include "MyColors.h"

#define N 50 // The number of discrete boxes to make up the gradient bar shape

ScrollBar::ScrollBar()
{
	// Set the Vertex Array to allocate 2 vertices to each pixel in the array
	// Therefore, N * 2 vertices are needed
	vertices.setPrimitiveType(sf::PrimitiveType::TriangleStrip);
	vertices.resize(N * 2);

	// How large each box should be to make a total 10x100 box
	double stepY = 1 / N;

	// Loop through all pixels, assigning two horizontally separated vertices (a bar) for each.
	for (unsigned int i = 0; i < N; i++)
	{
			// Compute the position of the bar in VertexArray
			// each bar has two cells of memory in the array
			unsigned int barIndex = i * 2;

			// Form a pointer to the relevant bar's START IN MEMORY
			sf::Vertex* bar = &vertices[barIndex];

			// (0, y_i) ------ (10, y_i)
			//   |            / |
			//   |          /   |
			//   |        /     |
			//   |      /       |
			//   |    /         |
			//   |  /           |
			//   |/             |
			// (0, y_i+1) --- (10, y_i+1)

			// Heights of boxes go between 0 and 100
			double y = i * 100 / N;

			// Values of boxes at these heights go between 10 - 5 = 5 and 0 - 5 = -5
			double value = static_cast<double>(i) * 10 / N - 5.;

			// Color gradient assigned to these heights
			sf::Color color = colorGradientWhite(value);

			// Adjust the vert positions
			bar[0].position = sf::Vector2f(0, y); // left
			bar[1].position = sf::Vector2f(10, y); // right

			// Fill appropriate colours (proportional to Y)
			bar[0].color = color; // left
			bar[1].color = color; // right
	}
	
	dragBox.setSize({10, 3});
	dragBox.setFillColor(sf::Color::Transparent);
	dragBox.setOutlineThickness(0.5);
}

void ScrollBar::setValue(double newValue)
{
	// Make sure it's in range
	if (value > 5)
	{
		newValue = 5;
	}
	else if (value < -5)
	{
		newValue = -5;
	}
	else
	{
		value = newValue;
	}

	dragBox.setPosition({ 0.f, (static_cast<float>(value) + 5) * 10 });
}

sf::Vector2f ScrollBar::getGlobalSize() const
{
	return getTransform().transformPoint(sf::Vector2f(10.f, 100.f));
}

sf::FloatRect ScrollBar::getGlobalBounds() const
{
	return getTransform().transformRect(vertices.getBounds());
}

void ScrollBar::onDrag(sf::Vector2f globalPos)
{
	sf::Vector2f localPos = getInverseTransform().transformPoint(globalPos);

	// Drag the box along the y only
	dragBox.setPosition({ 0.f, localPos.y });

	// Calculate new value by l'erping from (0, 100) to (-5, 5)
	value = localPos.y / 10 - 5;
}
