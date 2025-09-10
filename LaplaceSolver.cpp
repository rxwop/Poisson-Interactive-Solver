// LaplaceSolver.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "Presets.cpp"
using namespace Presets;

int main()
{
    interactive<40, 60>();


    ///////////////////////////// solve_laplace() example
    //std::vector<double> relaxations{ 1.1, 1.25, 1.35, 1.45, 2.1 };

    //for (double alpha : relaxations)
    //{
    //    sinZTrackConv<6>(30, alpha);
    //}



    //// Set the size (width == height) of the domain to solve (including boundary)
    //const size_t numPix = 30;

    //// Set physical size of pixels
    //double pixelWidth = 0.1;

    //// Create an initial array
    //// Def init to zeros
    //std::array<std::array<double, numPix>, numPix> psi{};

    //// Populate boundary conditions with the sin(x)sinh(y) function
    //for (unsigned int i = 0; i < numPix; i++) // top edge
    //{
    //    // The origin in schematic coordinates is at
    //    // (0.5, 0.5) in local coordinates.
    //    // The scale factor is the width of a pixel
    //    double x = pixelWidth * (i - 0.5);

    //    // The coordinates of the top edge in schematic coordinates is
    //    // half a pixel above y = 1
    //    double y = 1 + pixelWidth * 0.5;

    //    psi[i][numPix - 1] = sin(x) * sinh(y);
    //}
    //for (unsigned int j = 0; j < numPix; j++) // right edge
    //{
    //    // The origin in schematic coordinates is at
    //    // (0.5, 0.5) in local coordinates.
    //    // The scale factor is the width of a pixel
    //    double y = pixelWidth * (j - 0.5);

    //    // The coordinates of the right edge in schematic coordinates is
    //    // half a pixel right of x = 1
    //    double x = 1 + pixelWidth * 0.5;

    //    psi[numPix - 1][j] = sin(x) * sinh(y);
    //}
    //for (unsigned int i = 0; i < numPix - 1; i++) // bottom edge (no overcount)
    //{
    //    // The origin in schematic coordinates is at
    //    // (0.5, 0.5) in local coordinates.
    //    // The scale factor is the width of a pixel
    //    double x = pixelWidth * (i - 0.5);

    //    // The coordinates of the bottom edge in schematic coordinates is
    //    // half a pixel below y = 0
    //    double y = -pixelWidth * 0.5;

    //    psi[i][0] = sin(x) * sinh(y);
    //}
    //for (unsigned int j = 1; j < numPix - 1; j++) // left edge
    //{
    //    // The origin in schematic coordinates is at
    //    // (0.5, 0.5) in local coordinates.
    //    // The scale factor is the width of a pixel
    //    double y = pixelWidth * (j - 0.5);

    //    // The coordinates of the right edge in schematic coordinates is
    //    // half a pixel left of x = 0
    //    double x = -pixelWidth * 0.5;

    //    psi[0][j] = sin(x) * sinh(y);
    //}

    //// Declare container to hold three vectors of pixel history
    //std::tuple<std::vector<double>, std::vector<double>, std::vector<double>> historyVectors;

    //// Iterate and fill
    //historyVectors = Presets::solve_laplace(psi, 1.35, 50);

    //// Print history values for the first pixel
    //for (double value : std::get<0>(historyVectors))
    //{
    //    std::cout << value << std::endl;
    //}







    ///////////////////////////////// solve_poisson() example


    //// Set the size (width == height) of the domain to solve (including boundary)
    //const size_t numPix = 30;

    //// Set physical size of pixels
    //double pixelWidth = 0.1;

    //// Create an initial array
    //// Def init to zeros
    //std::array<std::array<double, numPix>, numPix> psi{};

    //// Create an fixed_psi array
    //// Def init to zeros
    //std::array<std::array<bool, numPix>, numPix> fixed_psi{};

    //// Populate boundary conditions with the sin(x)sinh(y) function
    //for (unsigned int i = 0; i < numPix; i++) // top edge
    //{
    //    // The origin in schematic coordinates is at
    //    // (0.5, 0.5) in local coordinates.
    //    // The scale factor is the width of a pixel
    //    double x = pixelWidth * (i - 0.5);

    //    // The coordinates of the top edge in schematic coordinates is
    //    // half a pixel above y = 1
    //    double y = 1 + pixelWidth * 0.5;

    //    psi[i][numPix - 1] = sin(x) * sinh(y);
    //    fixed_psi[i][numPix - 1] = true;
    //}
    //for (unsigned int j = 0; j < numPix; j++) // right edge
    //{
    //    // The origin in schematic coordinates is at
    //    // (0.5, 0.5) in local coordinates.
    //    // The scale factor is the width of a pixel
    //    double y = pixelWidth * (j - 0.5);

    //    // The coordinates of the right edge in schematic coordinates is
    //    // half a pixel right of x = 1
    //    double x = 1 + pixelWidth * 0.5;

    //    psi[numPix - 1][j] = sin(x) * sinh(y);
    //    fixed_psi[numPix - 1][j] = true;
    //}
    //for (unsigned int i = 0; i < numPix - 1; i++) // bottom edge (no overcount)
    //{
    //    // The origin in schematic coordinates is at
    //    // (0.5, 0.5) in local coordinates.
    //    // The scale factor is the width of a pixel
    //    double x = pixelWidth * (i - 0.5);

    //    // The coordinates of the bottom edge in schematic coordinates is
    //    // half a pixel below y = 0
    //    double y = -pixelWidth * 0.5;

    //    psi[i][0] = sin(x) * sinh(y);
    //    fixed_psi[i][0] = true;
    //}
    //for (unsigned int j = 1; j < numPix - 1; j++) // left edge
    //{
    //    // The origin in schematic coordinates is at
    //    // (0.5, 0.5) in local coordinates.
    //    // The scale factor is the width of a pixel
    //    double y = pixelWidth * (j - 0.5);

    //    // The coordinates of the right edge in schematic coordinates is
    //    // half a pixel left of x = 0
    //    double x = -pixelWidth * 0.5;

    //    psi[0][j] = sin(x) * sinh(y);
    //    fixed_psi[0][j] = true;
    //}



    //// Create an fixed_psi array
    //// Def init to zeros
    //std::array<std::array<double, numPix>, numPix> source{};

    //// Create a point charge
    //source[10][10] = 15.;

    //// Iterate and fill
    //Presets::solve_poisson(psi, fixed_psi, source);
}

