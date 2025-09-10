#pragma once
#include <array>
#include <SFML/Graphics.hpp>
#define arrowstrength 5.0

template <std::size_t width, std::size_t height>
class VectorFieldPlot : public sf::Drawable, public sf::Transformable
{
public:
	// Default constructor
	VectorFieldPlot();

	// A function that plots the values given
	// and links the plot to the referenced arrays
	void setArrows(std::array<std::array<double, height>, width>* valuesX, std::array<std::array<double, height>, width>* valuesY);

	// Changes arrows based on arrays
	void updateArrows();

private:
	// SFML draw function, allows target to be rendered
	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const
	{
		states.transform *= getTransform();
		states.texture = NULL;

		target.draw(vertices, states);
	}

	// Holds vertices to be rendered
	sf::VertexArray vertices;

	// Pointer to array from which values are taken
	std::array<std::array<double, height>, width>* arrayXPTR;

	// Pointer to array from which values are taken
	std::array<std::array<double, height>, width>* arrayYPTR;
};


template<std::size_t width, std::size_t height>
inline VectorFieldPlot<width, height>::VectorFieldPlot()
{
	// Set the Vertex Array to allocate 6 vertices (3 lines = 1 arrow) to each pixel in the array
	// Therefore, width * height * 6 vertices are needed
	vertices.setPrimitiveType(sf::PrimitiveType::Lines);
	vertices.resize(width * height * 6);
}

template<std::size_t width, std::size_t height>
inline void VectorFieldPlot<width, height>::setArrows(std::array<std::array<double, height>, width>* valuesX, std::array<std::array<double, height>, width>* valuesY)
{
	arrayXPTR = valuesX;
	arrayYPTR = valuesY;

	updateArrows();
}

template<std::size_t width, std::size_t height>
inline void VectorFieldPlot<width, height>::updateArrows()
{
	if (arrayXPTR && arrayYPTR)
	{
		// Dereference array for use
		std::array<std::array<double, height>, width>& arrayX = *arrayXPTR;
		std::array<std::array<double, height>, width>& arrayY = *arrayYPTR;

		// Loop through all pixels, creating an arrow for each.
		for (unsigned int i = 0; i < width - 1; i++)
		{
			for (unsigned int j = 0; j < height - 1; j++)
			{
				// Compute the position of the ARROW in VertexArray corresponding to pixel (i, j)
				// j * width skips "j rows" of the array, + i gets you to the right column
				// each arrow has six cells of memory in the array
				unsigned int arrowIndex = (i + j * width) * 6;

				// Form a pointer to the relevant arrow's START IN MEMORY
				sf::Vertex* arrow = &vertices[arrowIndex];


				sf::Vector2f root = sf::Vector2f(i, j);
				sf::Vector2f displacement = sf::Vector2f(arrayX[i][j] * arrowstrength, arrayY[i][j] * arrowstrength);

				// The first line is the field, displacing from (i, j)
				arrow[0].position = root;
				arrow[1].position = root + displacement;

				// The second line is angled at 30 deg
				arrow[2].position = root + displacement;
				arrow[3].position = root + displacement - 0.2f * displacement.rotatedBy(sf::degrees(30));

				// The third line is angled at -30 deg
				arrow[4].position = root + displacement;
				arrow[5].position = root + displacement - 0.2f * displacement.rotatedBy(sf::degrees(-30));
			}
		}
	}
}
