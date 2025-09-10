#pragma once
#include <array>
#include <SFML/Graphics.hpp>
#include "MyColors.h"

class PointCharge : public sf::CircleShape
{
public:
	// Constructor for a point charge
	PointCharge(sf::Vector2f& pos, double charge) {
		setPosition(pos);
		value = charge;

		setRadius(0.4);
		setOrigin({ 0.4, 0.4 });
		setFillColor(colorGradientWhite(charge));
	};

	double value;
};


// Handles the discretisation (interpolation to arrays) of discrete point charges
// Draws the point charges as an overlay
template <std::size_t width, std::size_t height>
class ChargeDiscretiser : public sf::Drawable, public sf::Transformable
{
public:

	ChargeDiscretiser(std::array<std::array<double, height>, width>* ptr) : chargePTR(ptr) {};

	// Recalculates discretised array values
	void calculateCharge();

	// Adds a new point charge
	void createCharge(sf::Vector2f& globalPos, double charge);

	// Checks against all charges to see which (if any) is intersected
	// If none are, returns NULL
	PointCharge* getIntersectedCharge(sf::Vector2f globalPos);

	// Deletes (if any) intersected charge
	// Returns false if no charge found
	bool deleteIntersectedCharge(sf::Vector2f globalPos);

	// Moves the charge (specified by iterator) to newPos
	void moveCharge(std::vector<PointCharge>::iterator& it, sf::Vector2f& newGlobalPos);

	// Deletes a point charge at the given iterator
	void deleteCharge(std::vector<PointCharge>::iterator& it);
private:
	// An external target array, to which the interpolation values are written
	std::array<std::array<double, height>, width>* chargePTR;

	// Stores all the point charges
	std::vector<PointCharge> charges;

	// SFML draw function, allows target to be rendered
	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const
	{
		states.transform *= getTransform();
		states.texture = NULL;

		for (PointCharge charge : charges)
		{
			target.draw(charge, states);
		}
	}
};



template<std::size_t width, std::size_t height>
inline void ChargeDiscretiser<width, height>::createCharge(sf::Vector2f& globalPos, double charge)
{
	sf::Vector2f localPos = getInverseTransform().transformPoint(globalPos);

	charges.emplace_back(localPos, charge);
}

template<std::size_t width, std::size_t height>
inline void ChargeDiscretiser<width, height>::calculateCharge()
{
	// Dereference for ease of access
	std::array<std::array<double, height>, width>& array = *chargePTR;

	// First wipe the array to zeros
	// N.B. this could be optimised to change only the values around moving charges
	for (size_t i = 0; i < width; i++)
	{
		for (size_t j = 0; j < height; j++)
		{
			array[i][j] = 0.;
		}
	}

	for (PointCharge& charge : charges)
	{
		double posX = charge.getPosition().x;
		double posY = charge.getPosition().y;


		// Prevent underflow
		if (posX < 0)
		{
			posX = 0;
		}
		if (posY < 0)
		{
			posY = 0;
		}

		// Find the grid point to the top left
		size_t i = static_cast<size_t>(floor(posX));
		size_t j = static_cast<size_t>(floor(posY));


		// Edges have periodic B.C.s
		// (ip, j) is the index of the pixel that is PHYSICALLY right of (i, j)
		// (im, j) is left of (m for minus one)
		// (i, jp) is above (p for plus)
		// etc...
		// for non-edges this is simply ip = i + 1
		// for edges, the domain wraps around
		size_t ip = i + 1;
		size_t jp = j + 1;

		if (ip == width)
		{
			ip = 0;
		}

		if (jp == height)
		{
			jp = 0;
		}

		// Find two (horizontal, vertical) l'erp factors (linear interpolation)
		double lerpX = posX - i; // (0, 1)
		double lerpY = posY - j; // (0, 1)

		// Fill appropriate grid squares with appropriate lerps of the charge
		// All the interpolations sum to one (charge conserved)
		// lerpX/Y are small if near the root position
		array[i][j] += (1 - lerpX) * (1 - lerpY) * charge.value;
		array[ip][j] += lerpX * (1 - lerpY) * charge.value;
		array[i][jp] += (1 - lerpX) * lerpY * charge.value;
		array[ip][jp] += lerpX * lerpY * charge.value;
	}
}

template<std::size_t width, std::size_t height>
PointCharge* ChargeDiscretiser<width, height>::getIntersectedCharge(sf::Vector2f globalPos)
{
	sf::Vector2f localPos = getInverseTransform().transformPoint(globalPos);

	// Loop through all charges
	for (PointCharge& charge : charges)
	{
		// Check if the position intersects a bounding box
		if (charge.getGlobalBounds().contains(localPos))
		{
			// If yes, break and return a pointer
			return &charge;
		}
	}

	// If none found, return null
	return NULL;
}

template<std::size_t width, std::size_t height>
bool ChargeDiscretiser<width, height>::deleteIntersectedCharge(sf::Vector2f globalPos)
{
	sf::Vector2f localPos = getInverseTransform().transformPoint(globalPos);

	// Loop through all charges
	for (auto it = begin(charges); it != end(charges); ++it)
	{
		// Check if the position intersects a bounding box
		if (it->getGlobalBounds().contains(localPos))
		{
			// If yes, break and return true
			deleteCharge(it);
			return true;
		}
	}

	// If none found, return false
	return false;
}

template<std::size_t width, std::size_t height>
void ChargeDiscretiser<width, height>::moveCharge(std::vector<PointCharge>::iterator& it, sf::Vector2f& newGlobalPos)
{
	sf::Vector2f localPos = getInverseTransform().transformPoint(newGlobalPos);
	it->setPosition(localPos);
}

template<std::size_t width, std::size_t height>
void ChargeDiscretiser<width, height>::deleteCharge(std::vector<PointCharge>::iterator& it)
{
	charges.erase(it);
}