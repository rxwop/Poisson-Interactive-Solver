#include "MyColors.h"

// Takes a value (-inf, inf) and colours it to a blue -> white -> red gradient
sf::Color colorGradientWhite(double value)
{
	// Flatten value to between (-1, 1)
	double lerpFactor = tanh(0.5 * value);

	// Scale to a strength of 255 colour
	uint8_t factor = static_cast <uint8_t> (255 - std::floor(200 * abs(lerpFactor)));

	// For positive values, fill red, else, blue
	if (lerpFactor > 0)
	{
		// Fill red (max value gives max red of 255)
		// floor to ensure no red greater than 255
		return sf::Color{ 255, factor, factor };
	}
	else
	{
		// Fill blue (max value gives max blue of 255)
		return sf::Color{ factor, factor, 255 };
	}
};

// Takes a value (-inf, inf) and colours it to a blue -> black -> red gradient
sf::Color colorGradientBlack(double value)
{
	// Flatten value to between (-1, 1)
	double lerpFactor = tanh(value);

	// Scale to a strength of 255 colour
	uint8_t factor = static_cast <uint8_t> (std::floor(255 * abs(lerpFactor)));

	// For positive values, fill red, else, blue
	if (lerpFactor > 0)
	{
		// Fill red (max value gives max red of 255)
		// floor to ensure no red greater than 255
		return sf::Color{ factor, 0, 0 };
	}
	else
	{
		// Fill blue (max value gives max blue of 255)
		return sf::Color{ 0, 0, factor };
	}
};