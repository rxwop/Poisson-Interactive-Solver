#pragma once
namespace Presets
{
	// Creates the full interactive window
	// width, height define the number of pixels
	template <size_t width, size_t height>
	void interactive();

	// Runs the CO25 example solving Laplace equation
	// 
	// intPixels specifies the number of INTERIOR pixels (width = height)
	// a one pixel thick boundary is added, with boundary condition Re(sin(z))
	// The interior spans a 1x1 physical space square
	// relaxation = optimum
	// maxIter iterations are run
	// if residuals fall below resThreshold, iteration stops
	//
	// A window opens to inspect the solution
	// Saves solution to csv file
	template <size_t intPixels>
	void sinZLaplace(size_t maxIter, double resThreshold);

	// Runs the sinZLaplace solve
	// Does not display a window
	// Writes historical values of three tracked pixels to csv
	// (equally spaced, centred on x)
	template <size_t intPixels>
	void sinZTrackConv(size_t maxIter, double relaxation);

	// Runs the CO25 example solving fluid flow
	// 
	// intPixels specifies the number of INTERIOR pixels (3 * width = height)
	// a one pixel thick boundary is added on top/bottom, with boundary condition f = y
	// The interior spans from y = -1 to 1
	// 
	// A circular obstacle of radius 0.5 is added in the centre (grounded boundary).
	// 
	// relaxation = optimum
	// maxIter iterations are run
	// if residuals fall below resThreshold, iteration stops
	// radius determines that of the circular obstacle in physical space
	//
	// A window opens to inspect the solution
	// Saves solution and obstacle pixels to csv files
	template <size_t intHeight>
	void circleFluid(size_t maxIter, double resThreshold, double radius);

	// Similar to above, but with a square obstacle (r = 0.5)
	template <size_t intHeight>
	void squareFluid(size_t maxIter, double resThreshold);

	// Similar to above, but with a bottleneck obstacle
	template <size_t intHeight>
	void neckedFluid(size_t maxIter, double resThreshold);






	// Author: Robin Wopalenski, Date : 02 / 03 / 2025
	// This function solves the Laplace’s equation using the over−relaxation method
	// Input :
	// * &init_psi : std::array<std::array> containing the initial \psi.
	// * alpha : the coefficient of over−relaxation.
	// * N_iter : maximum number of iterations performed.
	//
	// Output :
	// * std::tuple : 3-tuple of std::vector that each contain historical values of 3 points during
	// the iteration (1 in the upper half, 1 in the middle, and 1 in the lower half).
	//
	// Constraints :
	// * The boundaries of \psi are kept constant during the iterations.
	//
	template <size_t width, size_t height>
	std::tuple<std::vector<double>, std::vector<double>, std::vector<double>> solve_laplace(std::array<std::array<double, height>, width>& init_psi, double alpha, size_t N_iter);

	 
	//	Author: Robin Wopalenski, Date : 04 / 03 / 2025
		//	Solve Poisson’s equation, i.e.del ^ 2 \psi = source
		//	Input:
		//	∗ init_psi : 2D matrix containing the initial \psi values.
		//	∗ fixed_psi : 2D matrix that flags which elements in \psi are constants
		//	(i.e. 1 if it is kept constant, 0 otherwise).
		//	∗ source : 2D matrix indicating the source term of Poisson’s equation.
		//	
		//	Output :
		//	∗ psi : 2D matrix of \psi after solving Poisson’s equation
		//	
		//	Constraints:
		//	∗ The value of \alpha and number of iterations must be automatically adjusted inside
		//	the function.
		//	∗ init_psi, fixed_psi, and source must have the same size, it is the caller’s
		//	responsibility to make sure they are the same size, not the function’s.
	template <size_t width, size_t height>
	void solve_poisson(std::array<std::array<double, height>, width>& init_psi, std::array<std::array<bool, height>, width>& fixed_psi, std::array<std::array<double, height>, width>& source);
}