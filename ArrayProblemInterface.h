#pragma once
#include "HeatmapGrid.h"
#include "PoissonSolver.h"
#include "PixelInfoBox.h"
#include "SparseGrid.h"
#include "ChargeDiscretiser.h"
#include "ScrollBar.h"
#include "VectorFieldPlot.h"

template <size_t width, size_t height> class HeatmapGrid;

enum InterfaceInputMode
{
	INSPECT,
	BOUNDARY,
	CHARGE
};

// Combined class that:
// - holds all simulation data in arrays
// - draws the simulation data as pixels
// - actuates simulation
// - handles mouse input
template <size_t width, size_t height>
class ArrayProblemInterface : public sf::Drawable, public sf::Transformable
{
public:
	ArrayProblemInterface();

	// ----- ARRAYS -----
	// Stores the array solution's values
	std::array<std::array<double, height>, width> array;

	// Stores which pixels are fixed during iteration
	std::array<std::array<bool, height>, width> isFixed{ };

	// Stores the charge
	std::array<std::array<double, height>, width> charge{ };



	// Curl of solution X
	std::array<std::array<double, height>, width> curlX{ };
	// Curl of solution Y
	std::array<std::array<double, height>, width> curlY{ };

	// See streamPlot below
	bool drawStreamPlot{ false };


	// ----- EVENT HANDLING -----

	// Handles mouse click based on input mode
	void onClick(sf::Vector2f& globalPos);

	// Called if mouse is moving and pressed
	void onClickDrag(sf::Vector2f& globalPos);

	// Handles mouse click based on input mode
	void onRightClick(sf::Vector2f& globalPos);

	// Called if mouse is moving and pressed
	void onRightClickDrag(sf::Vector2f& globalPos);

	// Called when the mouse is moved
	void onMouseMove(sf::Vector2f& globalPos);

	void onZero() { valuePicker.setValue(0.0); };

	// Called when the input mode is changed
	void onSwitchMode();

	void onResize(sf::Vector2f& newSize);

	// Chooses how the inputs modify the data/display
	InterfaceInputMode inputMode{ InterfaceInputMode::INSPECT };


	// ----- BEHAVIOURS -----
	// Iterates until either residuals fall below threshold or maxIter is reached
	bool solveToResidual(double threshold, size_t maxIter);

	// Calculates curl of solution into [curl] arrays
	void calculateCurl();

	// Quick function to set all edges as fixed pixels
	void fixEdges();

	// ----- INSPECT
	// Moves the cursorBox to the relevant pixel
	void setInspectBox(std::pair<size_t, size_t> pixelCoords);

	// ----- GROUND
	// Sets the array pixel to [value], and fixes the pixel
	void setBoundary(std::pair<size_t, size_t>& pixelNum, double value);

	// ----- FREE
	// Unfixes the pixel (it may now be changed by iteration)
	void setFree(std::pair<size_t, size_t>& pixelNum);

	// ----- CHARGE

private:
	// SFML draw function, allows target to be rendered
	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const
	{
		states.transform *= getTransform();
		states.texture = NULL;

		// Draw both grids
		target.draw(solutionDisplay, states);
		target.draw(boundaryDisplay, states);
		target.draw(valuePicker, states);
		target.draw(chargeHandler, states);


		states.transform *= solutionDisplay.getTransform();
		if (drawCursorBox)
		{
			target.draw(cursorBox, states);
		}

		if (drawStreamPlot)
		{
			target.draw(streamPlot, states);
		}
	}

	// SFML Drawable to display the array as an interpolated grid of pixels
	HeatmapGrid<width, height> solutionDisplay;

	// SFML Drawable to display isFixed as a solid on/off pixel grid
	SparseGrid<width, height> boundaryDisplay;

	// SFML Drawable to display the vector field of fluid flow
	// resulting from the stream function solution to Poisson
	VectorFieldPlot<width, height> streamPlot;

	// SFML Drawable that is an interactive value picker
	ScrollBar valuePicker;

	// in INSPECT mode, an info box follows the cursor
	PixelInfoBox cursorBox;

	bool drawCursorBox{ false };

	// Pointer to the point charge that is held
	PointCharge* heldCharge;

	// Handles iteration
	PoissonSolver<width, height> solver;

	// Provides the inhomogeneity for Poisson's equation from point charge locations
	ChargeDiscretiser<width, height> chargeHandler{ &charge };
};



template<size_t width, size_t height>
ArrayProblemInterface<width, height>::ArrayProblemInterface()
{
	valuePicker.setScale({ 5, 5 });
	valuePicker.setPosition({ 0.5, 0.5 });

	// Link each display component to its respective data
	solutionDisplay.setPixels(&array);
	boundaryDisplay.setStates(&isFixed);
	streamPlot.setArrows(&curlX, &curlY);

	// Link the solver to be able to change these data
	solver.setValues(&array);
	solver.setFixed(&isFixed);
	solver.setCharge(&charge);
}

template<size_t width, size_t height>
void ArrayProblemInterface<width, height>::onClick(sf::Vector2f& globalPos)
{
	// Transform from window to interface coordinates
	sf::Vector2f localPos = getInverseTransform().transformPoint(globalPos);

	// Clear pointer to held charge
	heldCharge = NULL;

	// Only act this way if on grid
	if (boundaryDisplay.getGlobalBounds().contains(localPos))
	{
		switch (inputMode)
		{
		case INSPECT:
			break;

		case BOUNDARY:
		{
			// Find what pixel the mouse is on
			std::pair<size_t, size_t> pixelCoords = solutionDisplay.getClosestPixel(localPos);

			// Turn the clicked pixel into a boundary condition
			// Value given by the picker
			setBoundary(pixelCoords, valuePicker.getValue());

			boundaryDisplay.updatePixels();
		}
		break;

		case CHARGE:
		{
			// Find if the mouse is on a charge
			// Will be NULL if no charge found
			heldCharge = chargeHandler.getIntersectedCharge(localPos);

			if (!heldCharge) // if there is no charge, create one
			{
				chargeHandler.createCharge(localPos, valuePicker.getValue());
			}

			// Recalculate the charge distribution
			chargeHandler.calculateCharge();

			boundaryDisplay.updatePixels();
		}
		break;

		default:
			break;
		}
	}
}

template<size_t width, size_t height>
void ArrayProblemInterface<width, height>::onClickDrag(sf::Vector2f& globalPos)
{
	// Transform from window to interface coordinates
	sf::Vector2f localPos = getInverseTransform().transformPoint(globalPos);

	if (boundaryDisplay.getGlobalBounds().contains(localPos))
	{
		switch (inputMode)
		{
		case BOUNDARY:
		{
			// Find what pixel the mouse is on
			std::pair<size_t, size_t> pixelCoords = solutionDisplay.getClosestPixel(localPos);

			// Turn the clicked pixel into a boundary condition
			// Value given by the picker
			setBoundary(pixelCoords, valuePicker.getValue());

			boundaryDisplay.updatePixels();
		}
		break;

		case CHARGE:
		{
			if (heldCharge) // if charge is being dragged, move it
			{
				sf::Vector2f chargePos = chargeHandler.getInverseTransform().transformPoint(localPos);

				heldCharge->setPosition(chargePos);
			}

			// Recalculate the charge distribution
			chargeHandler.calculateCharge();

			boundaryDisplay.updatePixels();
		}
		break;

		default:
			break;
		}
	}
	else if (valuePicker.getGlobalBounds().contains(localPos))
	{
		valuePicker.onDrag(localPos);
	}
}

template<size_t width, size_t height>
void ArrayProblemInterface<width, height>::onRightClick(sf::Vector2f& globalPos)
{
	// Transform from window to interface coordinates
	sf::Vector2f localPos = getInverseTransform().transformPoint(globalPos);

	// Clear pointer to held charge
	heldCharge = NULL;

	if (boundaryDisplay.getGlobalBounds().contains(localPos))
	{
		switch (inputMode)
		{
		case CHARGE:
		{
			// Try and delete a charge at localPos
			bool deleted = chargeHandler.deleteIntersectedCharge(localPos);

			// Recalculate the charge distribution
			chargeHandler.calculateCharge();

			boundaryDisplay.updatePixels();
		}
		break;

		case BOUNDARY:
		{
			// Find what pixel the mouse is on
			std::pair<size_t, size_t> pixelCoords = solutionDisplay.getClosestPixel(localPos);

			// Turn the clicked pixel into a non-fixed one
			setFree(pixelCoords);

			boundaryDisplay.updatePixels();
		}
		break;

		default:
			break;
		}
	}
}

template<size_t width, size_t height>
void ArrayProblemInterface<width, height>::onRightClickDrag(sf::Vector2f& globalPos)
{
	// Transform from window to interface coordinates
	sf::Vector2f localPos = getInverseTransform().transformPoint(globalPos);

	if (boundaryDisplay.getGlobalBounds().contains(localPos))
	{
		switch (inputMode)
		{
		case BOUNDARY:
		{
			// Find what pixel the mouse is on
			std::pair<size_t, size_t> pixelCoords = solutionDisplay.getClosestPixel(localPos);

			// Turn the clicked pixel into a non-fixed one
			setFree(pixelCoords);

			boundaryDisplay.updatePixels();
		}
		break;

		case CHARGE:
		{
			// Try and delete a charge at localPos
			bool deleted = chargeHandler.deleteIntersectedCharge(localPos);

			// Recalculate the charge distribution
			chargeHandler.calculateCharge();

			boundaryDisplay.updatePixels();
		}
		break;

		default:
			break;
		}
	}
	else if (valuePicker.getGlobalBounds().contains(localPos))
	{
		valuePicker.onDrag(localPos);
	}
}


template<size_t width, size_t height>
void ArrayProblemInterface<width, height>::onMouseMove(sf::Vector2f& globalPos)
{
	// Transform from window to interface coordinates
	sf::Vector2f localPos = getInverseTransform().transformPoint(globalPos);

	// Reset drawCursor by default
	drawCursorBox = false;

	if (boundaryDisplay.getGlobalBounds().contains(localPos))
	{
		switch (inputMode)
		{
		case INSPECT:
		{
			// Enable drawing of box if mouse on grid
			drawCursorBox = true;

			// Find what pixel the mouse is on
			std::pair<size_t, size_t> pixelCoords = solutionDisplay.getClosestPixel(localPos);

			// Put the info box there
			setInspectBox(pixelCoords);
		}
		break;

		default:
			break;
		}
	}

}


template<size_t width, size_t height>
void ArrayProblemInterface<width, height>::onSwitchMode()
{
	// Stop holding
	heldCharge = NULL;

	// Stop drawing the Cursor box
	drawCursorBox = false;
}

template<size_t width, size_t height>
void ArrayProblemInterface<width, height>::onResize(sf::Vector2f& newSize)
{
	// Occupied width is the width of the valuePicker plus a buffer
	sf::Vector2f takenWidth{ valuePicker.getPosition().x + valuePicker.getGlobalSize().x + 0.5f, 0.f };

	// When given an available space to fill,
	// the objects should adhere to the SMALLEST
	// of the vertical/horizontal scale factors
	sf::Vector2f availableSize = newSize - takenWidth; // Size of the available region
	sf::Vector2f& availablePos = takenWidth; // Top right (origin) of the available region

	// Find smallest scale factor
	// +1 for the boundary pixels
	float scaleFactor = std::min(availableSize.x / width, availableSize.y / height);

	sf::Vector2f scale{ scaleFactor, scaleFactor };
	
	boundaryDisplay.setScale(scale);
	chargeHandler.setScale(scale);
	solutionDisplay.setScale(scale);

	boundaryDisplay.setPosition(availablePos);
	chargeHandler.setPosition(availablePos + sf::Vector2f(0.5, 0.5) * scaleFactor);
	solutionDisplay.setPosition(availablePos + sf::Vector2f(0.5, 0.5) * scaleFactor); // Slight offset to align centres

}

template<std::size_t width, std::size_t height>
void ArrayProblemInterface<width, height>::setInspectBox(std::pair<size_t, size_t> pixelCoords)
{
	// References to the coords to make code concise
	size_t& I = pixelCoords.first;
	size_t& J = pixelCoords.second;

	// Move the box to the right pixel and set its draw function to ON
	// Offset by (0.5, 0.5) to be centred on a pixel location
	cursorBox.setPosition({ I - 0.5f, J - 0.5f });
	drawCursorBox = true;

	// Notify it to display the right info
	cursorBox.setCoordinates(I, J);
	cursorBox.setValue(array[I][J]);
}

template<size_t width, size_t height>
void ArrayProblemInterface<width, height>::setBoundary(std::pair<size_t, size_t>& pixelNum, double value)
{
	// References to the coords to make code concise
	size_t& I = pixelNum.first;
	size_t& J = pixelNum.second;

	// Ground the pixel
	array[I][J] = value;
	isFixed[I][J] = true;

	// Update display
	boundaryDisplay.updatePixels();
}

template<size_t width, size_t height>
void ArrayProblemInterface<width, height>::setFree(std::pair<size_t, size_t>& pixelNum)
{
	// References to the coords to make code concise
	size_t& I = pixelNum.first;
	size_t& J = pixelNum.second;

	// Free the pixel
	isFixed[I][J] = false;
}

template<size_t width, size_t height>
bool ArrayProblemInterface<width, height>::solveToResidual(double threshold, size_t maxIter)
{
	// Run the solver on the array
	bool converged = solver.runToResidual(threshold, maxIter);

	// Colour the pixels in the solution display grid
	solutionDisplay.updatePixels();

	return converged;
}

template<size_t width, size_t height>
inline void ArrayProblemInterface<width, height>::calculateCurl()
{
	for (size_t i = 1; i < width; i++)
	{
		for (size_t j = 0; j < height; j++)
		{
			// Y component of curl is -df/dx
			// finite difference approximates df/dx as
			// f(x) - f(x - dx) / change
			// change = 1 here
			curlY[i][j] = - array[i][j] + array[i - 1][j];
		}
	}

	for (size_t i = 0; i < width; i++)
	{
		for (size_t j = 1; j < height; j++)
		{
			// X component of curl is df/dy
			curlX[i][j] = array[i][j] - array[i][j - 1];
		}
	}

	streamPlot.updateArrows();
}

template<size_t width, size_t height>
void ArrayProblemInterface<width, height>::fixEdges()
{
	for (unsigned int i = 0; i < width; i++) // top/bottom edge
	{
		isFixed[i][height - 1] = true;
		isFixed[i][0] = true;
	}
	for (unsigned int j = 1; j < height - 1; j++) // left/right edge (no overcount)
	{
		isFixed[width - 1][j] = true;
		isFixed[0][j] = true;
	}

	// Refresh display since fixed pixels have changed
	boundaryDisplay.updatePixels();
}
