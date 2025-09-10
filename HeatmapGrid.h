#pragma once
#include <array>
#include <SFML/Graphics.hpp>
#include "MyColors.h"
#include <SFML/Window.hpp>
#include <math.h>

// An SFML class to draw a grid of pixels (interpolated by colour)
// Linked to an external 2D array source
// Also has functionality to return a pixel from intersection with sf::Vector2f
template <std::size_t width, std::size_t height>
class HeatmapGrid : public sf::Drawable, public sf::Transformable
{
public:
	// Default constructor
	HeatmapGrid();

	// A function that colours the vertices to plot the values given
	// and links the heatmap to the referenced array
	void setPixels(std::array<std::array<double, height>, width>* values);

	// Recolours pixels based on linked array
	void updatePixels();

	// Returns the array coordinates of the closest (by distance) pixel
	// Input is global position, which is inverse transformed into a local position
	std::pair<size_t, size_t> getClosestPixel(sf::Vector2f globalPos);

	// Returns bounding box in the global coordinates
	sf::FloatRect getGlobalBounds() const;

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
	std::array<std::array<double, height>, width>* arrayPTR;

	// A bounding box for detection intersections
	sf::FloatRect bounds;
};




template<std::size_t width, std::size_t height>
HeatmapGrid<width, height>::HeatmapGrid()
{
	// Set the Vertex Array to allocate 6 vertices (2 tris) to each pixel in the array
	// The edge pixels are "cut off" on screen, occupying only one "edge" of a quad,
	// i.e. if i = 0 or j = 0, the pixel at (i, j) occupies only an edge.

	// (0, 0) ------ (1, 0)
	//   |            / |
	//   |          /   |
	//   |        /     |
	//   |      /       |
	//   |    /         |
	//   |  /           |
	//   |/             |
	// (0, 1) ------ (1, 1)

	// Therefore, (width - 1) * (height - 1) * 6 vertices are needed
	vertices.setPrimitiveType(sf::PrimitiveType::Triangles);
	vertices.resize((width - 1) * (height - 1) * 6);

	// Bounding box must span (0, 0) to (width - 1, height - 1)
	bounds.size = sf::Vector2f({ width - 1, height - 1 });

	// Loop through all pixels, creating two tris (a square) for each.
	for (unsigned int i = 0; i < width - 1; i++)
	{
		for (unsigned int j = 0; j < height - 1; j++)
		{
			// Compute the position of the QUAD in VertexArray corresponding to pixel (i, j)
			// j * width skips "j rows" of the array, + i gets you to the right column
			// each quad has six cells of memory in the array
			unsigned int quadIndex = (i + j * (width - 1)) * 6;

			// Form a pointer to the relevant quad's START IN MEMORY
			sf::Vertex* quad = &vertices[quadIndex];

			// (i, j) ------ (i+1, j)
			//   |            / |
			//   |          /   |
			//   |        /     |
			//   |      /       |
			//   |    /         |
			//   |  /           |
			//   |/             |
			// (i, j+1) --- (i+1, j+1)

			// Adjust the first tri to lie in a 1 x 1 square, with top left at (i, j)
			quad[0].position = sf::Vector2f(i, j); // top left
			quad[1].position = sf::Vector2f(i, j + 1); // bottom left
			quad[2].position = sf::Vector2f(i + 1, j); // top right

			// Second tri shares the final two vertices as its first, completing the square
			quad[3].position = sf::Vector2f(i + 1, j); // top right
			quad[4].position = sf::Vector2f(i, j + 1); // bottom left
			quad[5].position = sf::Vector2f(i + 1, j + 1); // bottom right
		}
	}
}

template<std::size_t width, std::size_t height>
void HeatmapGrid<width, height>::setPixels(std::array<std::array<double, height>, width>* values)
{
	// link external values to be the array from which we draw pixels
	arrayPTR = values;

	updatePixels();
}

template<std::size_t width, std::size_t height>
void HeatmapGrid<width, height>::updatePixels()
{
	if (arrayPTR)
	{
		// Dereference array for use
		std::array<std::array<double, height>, width>& array = *arrayPTR;

		// Loop through all pixels, creating two tris (a square) for each.
		for (unsigned int i = 0; i < width - 1; i++)
		{
			for (unsigned int j = 0; j < height - 1; j++)
			{
				// Compute the position of the QUAD in VertexArray corresponding to pixel (i, j)
				// j * width skips "j rows" of the array, + i gets you to the right column
				// each quad has six cells of memory in the array
				unsigned int quadIndex = (i + j * (width - 1)) * 6;

				// Form a pointer to the relevant quad's START IN MEMORY
				sf::Vertex* quad = &vertices[quadIndex];

				// (i, j) ------ (i+1, j)
				//   |            / |
				//   |          /   |
				//   |        /     |
				//   |      /       |
				//   |    /         |
				//   |  /           |
				//   |/             |
				// (i, j+1) --- (i+1, j+1)

				// Colour the quad with the relevant array data
				quad[0].color = colorGradientBlack(array[i][j]); // top left
				quad[1].color = colorGradientBlack(array[i][j + 1]); // bottom left
				quad[2].color = colorGradientBlack(array[i + 1][j]); // top right

				quad[3].color = colorGradientBlack(array[i + 1][j]); // top right
				quad[4].color = colorGradientBlack(array[i][j + 1]); // bottom left
				quad[5].color = colorGradientBlack(array[i + 1][j + 1]); // bottom right

				// This can be optimised at the cost of legibility by reducing the number of array calls
				// The values[i][j] entry needs only be extracted ONCE
				// It can then fill all six relevant vertices (of different quads)
				// Compare with here: values[i][j] is extracted anew for every quad
			}
		}
	}
}

template<std::size_t width, std::size_t height>
std::pair<size_t, size_t> HeatmapGrid<width, height>::getClosestPixel(sf::Vector2f globalPos)
{
	// get local coordinates
	sf::Vector2f localPos = getInverseTransform().transformPoint(globalPos);


	// Find the i, j coordinates of the CLOSEST pixel
	// Cases to make sure these ARE array indices
	size_t selectedI;
	if (localPos.x > width)
	{
		selectedI = width;
	}
	else if (localPos.x < 0)
	{
		selectedI = 0;
	}
	else
	{
		selectedI = static_cast <size_t> (round(localPos.x));
	}

	size_t selectedJ;
	if (localPos.y > height)
	{
		selectedJ = height;
	}
	else if (localPos.y < 0)
	{
		selectedJ = 0;
	}
	else
	{
		selectedJ = static_cast <size_t> (round(localPos.y));
	}

	return std::pair<size_t, size_t>(selectedI, selectedJ);
}

template<std::size_t width, std::size_t height>
sf::FloatRect HeatmapGrid<width, height>::getGlobalBounds() const
{
	// Take local bounding box, turn into global coords with the transformation matrix
	return getTransform().transformRect(bounds);
}
