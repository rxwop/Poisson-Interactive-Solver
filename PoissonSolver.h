#pragma once
#include <array>
#define _USE_MATH_DEFINES
#include <math.h>


// A class that, once instantiated, mutates an external array
// nextIteration() is used to solve Poisson's equation
// A pointer to a boolean array of pixels to keep fixed is required
template <std::size_t width, std::size_t height>
class PoissonSolver
{
public:
	// Default constructor
	PoissonSolver();

	// Overloaded constructor
	PoissonSolver(double relax);

	// Sets the relaxation parameter
	void setRelaxation(double value) { relaxation = value; };

	// Pointer to the array which will be solved upon
	// Use to set an initial solution
	void setValues(std::array<std::array<double, height>, width>* ptr) { arrayPTR = ptr; };

	// Pointer to the boolean array answering if a pixel is fixed
	// Fixed pixels do not change over iteration
	void setFixed(std::array<std::array<bool, height>, width>* ptr) { isFixedPTR = ptr; };

	// Pointer to the array storing charge
	// NOTE this is q(i, j) = d^2 * f(i, j)
	// i.e. charge density/inhomogeneity times pixel area
	void setCharge(std::array<std::array<double, height>, width>* ptr) { chargePTR = ptr; };

	// Iterates the solver, updating the values & residuals arrays
	void nextIteration();

	// Calculates residuals to solution
	void calculateResiduals();

	// Iterates the solver for maxIterations
	void run(size_t maxIter);

	// Iterates the solver until the residuals fall uniformly below threshold
	// Returns false if maxIterations is reached
	bool runToResidual(double threshold, size_t maxIter);

	std::array<std::array<double, height>, width>* getValues() { return arrayPTR; };

private:
	// Parameter of iteration, controls the size of resultant change
	double relaxation;

	// Contains the discretised sample values at each iteration
	std::array<std::array<double, height>, width>* arrayPTR;
	
	// Demarcates pixels to be unchanged during iteration
	std::array<std::array<bool, height>, width>* isFixedPTR;

	// An array for the charge used in iteration
	std::array<std::array<double, height>, width>* chargePTR;

	// An intermediary array storing the residuals
	// At each iteration, these are added on to the values
	// Value-intialised to an array of zeroes
	std::array<std::array<double, height>, width> residuals{ };

	// Checks if all residuals from previous iteration are <= the value provided
	bool isResidualBelow(double value);
};


template<std::size_t width, std::size_t height>
PoissonSolver<width, height>::PoissonSolver()
{
	// Relaxation defaults to optimal
	relaxation = 2 / (1 + sqrt(1 - 0.25 * pow(cos(M_PI / width) + cos(M_PI / height), 2)));
}

template<std::size_t width, std::size_t height>
PoissonSolver<width, height>::PoissonSolver(double relax)
{
	relaxation = relax;
}

template<std::size_t width, std::size_t height>
inline void PoissonSolver<width, height>::nextIteration()
{
	if (arrayPTR && isFixedPTR && chargePTR)
	{
		// Dereference for access to array
		std::array<std::array<double, height>, width>& array = *arrayPTR;
		std::array<std::array<bool, height>, width>& isFixed = *isFixedPTR;
		std::array<std::array<double, height>, width>& charge = *chargePTR;

		// All non-edge pixels are updated with their four neighbours
		for (unsigned int i = 0; i < width; i++)
		{
			for (unsigned int j = 0; j < height; j++)
			{
				// Only need to calculate residuals for non-fixed pixels
				if (!isFixed[i][j])
				{
					double old_value = array[i][j];

					// Edges have periodic B.C.s
					// (ip, j) is the index of the pixel that is PHYSICALLY right of (i, j)
					// (im, j) is left of (m for minus one)
					// (i, jp) is above (p for plus)
					// etc...
					// for non-edges this is simply ip = i + 1
					// for edges, the domain wraps around
					size_t ip = i + 1, im = i - 1;
					size_t jp = j + 1, jm = j - 1;

					if (i == 0)
					{
						im = width - 1;
					}
					else if (i == width - 1)
					{
						ip = 0;
					}

					if (j == 0)
					{
						jm = height - 1;
					}
					else if (j == height - 1)
					{
						jp = 0;
					}

					// Calculate the iteration difference (residual)
					// Save in residuals array
					double residual = array[i][jp] + array[i][jm] + array[ip][j] + array[im][j] - 4 * old_value + charge[i][j];
					residuals[i][j] = residual;

					// Update the value to the next iteration
					array[i][j] = relaxation * 0.25 * residual + old_value;
				}
			}
		}
	}
}

template<std::size_t width, std::size_t height>
void PoissonSolver<width, height>::calculateResiduals()
{
	if (arrayPTR && isFixedPTR && chargePTR)
	{
		// Dereference for access to array
		std::array<std::array<double, height>, width>& array = *arrayPTR;
		std::array<std::array<bool, height>, width>& isFixed = *isFixedPTR;
		std::array<std::array<double, height>, width>& charge = *chargePTR;

		// All non-edge pixels are updated with their four neighbours
		for (unsigned int i = 0; i < width; i++)
		{
			for (unsigned int j = 0; j < height; j++)
			{
				// Only need to calculate residuals for non-fixed pixels
				if (!isFixed[i][j])
				{
					double old_value = array[i][j];

					// Edges have periodic B.C.s
					// (ip, j) is the index of the pixel that is PHYSICALLY right of (i, j)
					// (im, j) is left of (m for minus one)
					// (i, jp) is above (p for plus)
					// etc...
					// for non-edges this is simply ip = i + 1
					// for edges, the domain wraps around
					size_t ip = i + 1, im = i - 1;
					size_t jp = j + 1, jm = j - 1;

					if (i == 0)
					{
						im = width - 1;
					}
					else if (i == width - 1)
					{
						ip = 0;
					}

					if (j == 0)
					{
						jm = height - 1;
					}
					else if (j == height - 1)
					{
						jp = 0;
					}

					// Calculate the iteration difference (residual)
					// Save in residuals array
					double residual = array[i][jp] + array[i][jm] + array[ip][j] + array[im][j] - 4 * old_value + charge[i][j];
					residuals[i][j] = residual;
				}
			}
		}
	}
}

template<std::size_t width, std::size_t height>
void PoissonSolver<width, height>::run(size_t maxIter)
{
	for (unsigned int i = 0; i < maxIter; i++)
	{
		nextIteration();
	}
}

template<std::size_t width, std::size_t height>
bool PoissonSolver<width, height>::runToResidual(double threshold, size_t maxIter)
{
	// Prevents iterator giving up before even starting due to unintialised "zero" residuals
	calculateResiduals();

	for (size_t i = 0; i < maxIter; i++)
	{
		// Check if threshold achieved
		// Break the loop and confirm succesful convergence
		if (isResidualBelow(threshold))
		{
			return true;
		}

		nextIteration();
	}

	// If all iterations complete with no threshold break, return false
	return false;
}

template<std::size_t width, std::size_t height>
bool PoissonSolver<width, height>::isResidualBelow(double value)
{
	// Dereference for access to array
	std::array<std::array<bool, height>, width>& isFixed = *isFixedPTR;

	// Loop through residuals to check
	for (unsigned int i = 0; i < width; i++)
	{
		for (unsigned int j = 0; j < height; j++)
		{
			if (!isFixed[i][j]) // only check non-fixed pixels
			{
				// As soon as the condition is met, break the loop
				if (abs(residuals[i][j]) > value)
				{
					return false;
				}
			}
		}
	}

	// If no residuals fail the test, return true
	return true;
}
