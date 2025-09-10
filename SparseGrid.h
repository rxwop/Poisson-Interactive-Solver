#pragma once
#include <array>
#include <SFML/Graphics.hpp>

// An SFML class to draw a grid of pixels (on or off)
// Linked to an external 2D boolean array source
template <std::size_t width, std::size_t height>
class SparseGrid : public sf::Drawable, public sf::Transformable
{
public:
	// Default constructor
	SparseGrid();

	// A function that turns on/off the pixels based on the values array
	// and links to the referenced array
	void setStates(std::array<std::array<bool, height>, width>* values);

	// Turns on/off pixels based on linked array
	void updatePixels();

	// Returns the transformed bounding box
	sf::FloatRect getGlobalBounds() const { return getTransform().transformRect(vertices.getBounds()); };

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

	// Pointer to array from which on/off states are taken
	std::array<std::array<bool, height>, width>* arrayPTR;

	const sf::Color onColor{ 255, 255, 255, 50 };
	const sf::Color offColor{ 255, 255, 255, 0 };
};






template<std::size_t width, std::size_t height>
inline SparseGrid<width, height>::SparseGrid()
{
	// Set the Vertex Array to allocate 6 vertices (2 tris) to each pixel in the array
	// Each pixel gets a full quad that is either on or off

	// Therefore, width * height * 6 vertices are needed
	vertices.setPrimitiveType(sf::PrimitiveType::Triangles);
	vertices.resize(width * height * 6);

	// Loop through all pixels, creating two tris (a square) for each.
	for (unsigned int i = 0; i < width; i++)
	{
		for (unsigned int j = 0; j < height; j++)
		{
			// Compute the position of the QUAD in VertexArray corresponding to pixel (i, j)
			// j * width skips "j rows" of the array, + i gets you to the right column
			// each quad has four cells of memory in the array
			unsigned int quadIndex = (i + j * width) * 6;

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

			// Colour all vertices on
			for (unsigned int i = 0; i < 6; i++)
			{
				quad[i].color = onColor;
			}
		}
	}
}

template<std::size_t width, std::size_t height>
void SparseGrid<width, height>::setStates(std::array<std::array<bool, height>, width>* values)
{
	// link external values to be the array from which we draw pixels
	arrayPTR = values;

	updatePixels();
}

template<std::size_t width, std::size_t height>
void SparseGrid<width, height>::updatePixels()
{
	if (arrayPTR)
	{
		// Dereference array for use
		std::array<std::array<bool, height>, width>& array = *arrayPTR;

		// Loop through all pixels, colouring two tris (a square) for each.
		for (unsigned int i = 0; i < width; i++)
		{
			for (unsigned int j = 0; j < height; j++)
			{
				// Compute the position of the QUAD in VertexArray corresponding to pixel (i, j)
				// j * width skips "j rows" of the array, + i gets you to the right column
				// each quad has six cells of memory in the array
				unsigned int quadIndex = (i + j * width) * 6;

				// Form a pointer to the relevant quad's START IN MEMORY
				sf::Vertex* quad = &vertices[quadIndex];

				if (array[i][j])
				{
					// Colour all vertices on
					for (unsigned int i = 0; i < 6; i++)
					{
						quad[i].color = onColor;
					}
				}
				else
				{
					// Colour all vertices off
					for (unsigned int i = 0; i < 6; i++)
					{
						quad[i].color = offColor;
					}
				}
			}
		}
	}
}

