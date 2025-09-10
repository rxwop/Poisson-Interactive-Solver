#include <SFML/Graphics.hpp>
#include "ArrayProblemInterface.h"
#include <iostream>
#include <fstream>
#include "Presets.h"

template <size_t width, size_t height>
void Presets::interactive()
{
    // Create a Program Window
    sf::RenderWindow window(sf::VideoMode({ 1000, 1000 }), "A grid");

    // Create a Laplace Problem of size (width, height)
    ArrayProblemInterface<width, height> interface;

    // Resize elements to fit window
    sf::Vector2f windowSize{ window.getSize() };
    interface.onResize(windowSize);

    // Setup a fun example
    double pixelWidth = 1.0 / width;
    // Populate boundary conditions with the sin(x)sinh(y) function
    for (unsigned int i = 0; i < width; i++) // top edge
    {
        // The origin in schematic coordinates is at
        // (0.5, 0.5) in local coordinates.
        // The scale factor is the width of a pixel
        double x = pixelWidth * (i - 0.5);

        // The coordinates of the top edge in schematic coordinates is
        // half a pixel above y = 1
        double y = 1 + pixelWidth * 0.5;

        interface.array[i][height - 1] = 5 * sin(15 * x);
    }
    // Fix edges
    interface.fixEdges();

    // Run iterations until the residuals are below 0.01
    bool hasConverged = interface.solveToResidual(0.01, 30);




    // Useful for checks with mouse; both variables are updated with events
    // Initialise a global position vector for the mouse
    sf::Vector2f mousePos;

    // Loop whilst window still open
    while (window.isOpen())
    {

        // Dispatch any Events in the queue one by one by pollEvent()
        while (const std::optional event = window.pollEvent())
        {
            // Check to close the window
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            // Check if window resized
            if (const sf::Event::Resized* resize = event->getIf<sf::Event::Resized>())
            {
                // Find the new bottom right corner
                sf::Vector2f cornerCoords = sf::Vector2f(resize->size);

                // Construct bound box of everything contained within the window
                sf::FloatRect newBounds{ sf::Vector2f(), cornerCoords };

                // Expand the view
                window.setView(sf::View(newBounds));

                interface.onResize(cornerCoords);
            }

            // Check all key presses
            else if (const sf::Event::KeyPressed* keyPress = event->getIf<sf::Event::KeyPressed>())
            {
                interface.onSwitchMode();

                switch (keyPress->code)
                {
                case sf::Keyboard::Key::B:
                    // switch the interface into "GROUND" mode
                    interface.inputMode = InterfaceInputMode::BOUNDARY;
                    std::cout << "Modify Boundary" << std::endl;
                    break;

                case sf::Keyboard::Key::I:
                    // switch the interface into "INSPECT" mode
                    interface.inputMode = InterfaceInputMode::INSPECT;
                    std::cout << "Inspect Solution" << std::endl;

                    break;

                case sf::Keyboard::Key::Q:
                    // switch the interface into "CHARGE" mode
                    interface.inputMode = InterfaceInputMode::CHARGE;
                    std::cout << "Charge Edit" << std::endl;

                    break;

                case sf::Keyboard::Key::Num0:
                    // Set value picker to 0 exactly
                    interface.onZero();

                    break;

                case sf::Keyboard::Key::S:
                    // Toggle streamplot draw
                    interface.drawStreamPlot = !interface.drawStreamPlot;

                    break;

                default:
                    break;
                }
            }

            else if (const sf::Event::MouseMoved* mouseMove = event->getIf<sf::Event::MouseMoved>())
            {
                // Get the current Mouse position in global coordinates
                // Only called when the mouse moves!
                mousePos = window.mapPixelToCoords(mouseMove->position);


                // Send to display handler
                interface.onMouseMove(mousePos);

                // If it's click and drag, do onClick
                if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
                {
                    interface.onClickDrag(mousePos);
                }
                else if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
                {
                    interface.onRightClickDrag(mousePos);
                }
            }

            else if (const sf::Event::MouseButtonPressed* mouseClick = event->getIf<sf::Event::MouseButtonPressed>())
            {
                // Get the current Mouse position in global coordinates
                mousePos = window.mapPixelToCoords(mouseClick->position);

                if (mouseClick->button == sf::Mouse::Button::Left)
                {
                    interface.onClick(mousePos);
                }
                else if (mouseClick->button == sf::Mouse::Button::Right)
                {
                    interface.onRightClick(mousePos);
                }
            }
        }

        // Every tick, run solver to [threshold] or until [maxIter] iterations
        // This does no calculation if it is already solved
        interface.solveToResidual(0.01, 30);

        // If the curl is drawn, calculate it each tick
        if (interface.drawStreamPlot)
        {
            interface.calculateCurl();
        }

        // Reset graphics buffer
        window.clear();
        // Draw objects
        window.draw(interface);
        // Show new frame
        window.display();
    }
}



template <size_t intPixels>
void Presets::sinZLaplace(size_t maxIter, double resThreshold)
{
    // Create a Program Window
    sf::RenderWindow window(sf::VideoMode({ 1000, 1000 }), "Laplace Solver");

    // Add two for a one thick boundary
    const size_t numPix = intPixels + 2;

    // Set a physical pixel width
    // should make a total physical length of 1.0
    double pixelWidth = 1.0 / intPixels;

    // Create a Laplace Problem of size (numPix, numPix)
    ArrayProblemInterface<numPix, numPix> interface;

    // Resize elements to fit window
    sf::Vector2f windowSize{ window.getSize() };
    interface.onResize(windowSize);

    // Populate boundary conditions with the sin(x)sinh(y) function
    for (unsigned int i = 0; i < numPix; i++) // top edge
    {
        // The origin in schematic coordinates is at
        // (0.5, 0.5) in local coordinates.
        // The scale factor is the width of a pixel
        double x = pixelWidth * (i - 0.5);

        // The coordinates of the top edge in schematic coordinates is
        // half a pixel above y = 1
        double y = 1 + pixelWidth * 0.5;

        interface.array[i][numPix - 1] = sin(x) * sinh(y);
    }
    for (unsigned int j = 0; j < numPix; j++) // right edge
    {
        // The origin in schematic coordinates is at
        // (0.5, 0.5) in local coordinates.
        // The scale factor is the width of a pixel
        double y = pixelWidth * (j - 0.5);

        // The coordinates of the right edge in schematic coordinates is
        // half a pixel right of x = 1
        double x = 1 + pixelWidth * 0.5;

        interface.array[numPix - 1][j] = sin(x) * sinh(y);
    }
    for (unsigned int i = 0; i < numPix - 1; i++) // bottom edge (no overcount)
    {
        // The origin in schematic coordinates is at
        // (0.5, 0.5) in local coordinates.
        // The scale factor is the width of a pixel
        double x = pixelWidth * (i - 0.5);

        // The coordinates of the bottom edge in schematic coordinates is
        // half a pixel below y = 0
        double y = - pixelWidth * 0.5;

        interface.array[i][0] = sin(x) * sinh(y);
    }
    for (unsigned int j = 1; j < numPix - 1; j++) // left edge
    {
        // The origin in schematic coordinates is at
        // (0.5, 0.5) in local coordinates.
        // The scale factor is the width of a pixel
        double y = pixelWidth * (j - 0.5);

        // The coordinates of the right edge in schematic coordinates is
        // half a pixel left of x = 0
        double x = - pixelWidth * 0.5;

        interface.array[0][j] = sin(x) * sinh(y);
    }

    // Fix edges
    interface.fixEdges();

    // Run iterations until the residuals are below threshold
    bool hasConverged = interface.solveToResidual(resThreshold, maxIter);

    std::cout << hasConverged << std::endl;


    // Open a CSV file and write to it
    std::ofstream outputFile;
    outputFile.open("sinz_laplace_solution.csv");

    for (size_t i = 0; i < numPix; i++)
    {
        for (size_t j = 0; j < numPix; j++)
        {
            outputFile << interface.array[i][j];

            if (j == numPix - 1)
            {
                outputFile << "\n";
            }
            else
            {
                outputFile << ",";
            }
        }
    }

    outputFile.close();




    // Draw objects
    window.draw(interface);
    // Show new frame
    window.display();

    
    sf::Vector2f mousePos;

    // Loop whilst window still open
    while (window.isOpen())
    {
        // Dispatch any Events in the queue one by one by pollEvent()
        while (const std::optional event = window.pollEvent())
        {
            // Check to close the window
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            // Check if window resized
            if (const sf::Event::Resized* resize = event->getIf<sf::Event::Resized>())
            {
                // Find the new bottom right corner
                sf::Vector2f cornerCoords = sf::Vector2f(resize->size);

                // Construct bound box of everything contained within the window
                sf::FloatRect newBounds{ sf::Vector2f(), cornerCoords };

                // Expand the view
                window.setView(sf::View(newBounds));

                interface.onResize(cornerCoords);
            }

            else if (const sf::Event::MouseMoved* mouseMove = event->getIf<sf::Event::MouseMoved>())
            {
                // Get the current Mouse position in global coordinates
                // Only called when the mouse moves!
                mousePos = window.mapPixelToCoords(mouseMove->position);


                // Send to display handler
                interface.onMouseMove(mousePos);
            }
        }


        // Reset graphics buffer
        window.clear();
        // Draw objects
        window.draw(interface);
        // Show new frame
        window.display();
    }
}

template<size_t intPixels>
void Presets::sinZTrackConv(size_t maxIter, double relaxation)
{
    // Add two for a one thick boundary
    const size_t numPix = intPixels + 2;

    // Set a physical pixel width
    // should make a total physical length of 1.0
    double pixelWidth = 1.0 / intPixels;


    // Create a Laplace Problem of size
    PoissonSolver<numPix, numPix> solver;

    // Create an initial array
    // Def init to zeros
    std::array<std::array<double, numPix>, numPix> psi{};

    // Create a boundary fixing boolean array
    // Def init to zeros
    std::array<std::array<bool, numPix>, numPix> isBoundary{};

    // Create a source density array (it is zero for Laplace)
    // Def init to zeros
    std::array<std::array<double, numPix>, numPix> charge{};

    // Link the solver to its mutable external data
    // Init-psi will be modified IN PLACE
    solver.setFixed(&isBoundary);
    solver.setCharge(&charge);
    solver.setValues(&psi);

    solver.setRelaxation(relaxation);


    // Populate boundary conditions with the sin(x)sinh(y) function
    for (unsigned int i = 0; i < numPix; i++) // top edge
    {
        // The origin in schematic coordinates is at
        // (0.5, 0.5) in local coordinates.
        // The scale factor is the width of a pixel
        double x = pixelWidth * (i - 0.5);

        // The coordinates of the top edge in schematic coordinates is
        // half a pixel above y = 1
        double y = 1 + pixelWidth * 0.5;

        psi[i][numPix - 1] = sin(x) * sinh(y);
    }
    for (unsigned int j = 0; j < numPix; j++) // right edge
    {
        // The origin in schematic coordinates is at
        // (0.5, 0.5) in local coordinates.
        // The scale factor is the width of a pixel
        double y = pixelWidth * (j - 0.5);

        // The coordinates of the right edge in schematic coordinates is
        // half a pixel right of x = 1
        double x = 1 + pixelWidth * 0.5;

        psi[numPix - 1][j] = sin(x) * sinh(y);
    }
    for (unsigned int i = 0; i < numPix - 1; i++) // bottom edge (no overcount)
    {
        // The origin in schematic coordinates is at
        // (0.5, 0.5) in local coordinates.
        // The scale factor is the width of a pixel
        double x = pixelWidth * (i - 0.5);

        // The coordinates of the bottom edge in schematic coordinates is
        // half a pixel below y = 0
        double y = -pixelWidth * 0.5;

        psi[i][0] = sin(x) * sinh(y);
    }
    for (unsigned int j = 1; j < numPix - 1; j++) // left edge
    {
        // The origin in schematic coordinates is at
        // (0.5, 0.5) in local coordinates.
        // The scale factor is the width of a pixel
        double y = pixelWidth * (j - 0.5);

        // The coordinates of the right edge in schematic coordinates is
        // half a pixel left of x = 0
        double x = -pixelWidth * 0.5;

        psi[0][j] = sin(x) * sinh(y);
    }

    // Fix all the edges
    for (unsigned int i = 0; i < numPix; i++) // top edge
    {
        isBoundary[i][numPix - 1] = true;
    }
    for (unsigned int j = 0; j < numPix; j++) // right edge
    {
        isBoundary[numPix - 1][j] = true;
    }
    for (unsigned int i = 0; i < numPix - 1; i++) // bottom edge (no overcount)
    {
        isBoundary[i][0] = true;
    }
    for (unsigned int j = 1; j < numPix - 1; j++) // left edge
    {
        isBoundary[0][j] = true;
    }

    // set up empty storage vectors for pixel history
    std::vector<double> pix1, pix2, pix3;

    // Set up the pixel indices of three pixels, at about quarter way through the grid
    size_t j1 = static_cast<size_t>(floor(numPix / 4));
    size_t j2 = static_cast<size_t>(floor(numPix / 2));
    size_t j3 = static_cast<size_t>(floor(numPix * 3 / 4));

    // All track pixels have the same x
    size_t i = static_cast<size_t>(floor(numPix / 2));

    // Store the tracked pixel values
    pix1.push_back(psi[i][j1]);
    pix2.push_back(psi[i][j2]);
    pix3.push_back(psi[i][j3]);

    // Carry out N_iter iterations
    for (size_t n = 0; n < maxIter; n++)
    {
        solver.nextIteration();

        // Store the tracked pixel values
        pix1.push_back(psi[i][j1]);
        pix2.push_back(psi[i][j2]);
        pix3.push_back(psi[i][j3]);
    }

    // Print the locations of all pixels and the relaxation
    std::cout << "relaxation: " << relaxation << std::endl;
    std::cout << "pixel 1 coords: (" << i + 1 << ", " << j1 + 1 << ")" << std::endl;
    std::cout << "pixel 2 coords: (" << i + 1 << ", " << j2 + 1 << ")" << std::endl;
    std::cout << "pixel 3 coords: (" << i + 1 << ", " << j3 + 1 << ")" << std::endl;


    // Open a CSV file and write to it
    std::ofstream outputFile;
    outputFile.open("sinz_pixel1_conv_" + std::to_string(relaxation) + ".csv");


    for (size_t j = 0; j < maxIter; j++)
    {
        outputFile << pix1[j];

        if (j == maxIter - 1)
        {
            outputFile << "\n";
        }
        else
        {
            outputFile << ",";
        }
    }

    outputFile.close();

    // Open a CSV file and write to it
    outputFile.open("sinz_pixel2_conv_" + std::to_string(relaxation) + ".csv");


    for (size_t j = 0; j < maxIter; j++)
    {
        outputFile << pix2[j];

        if (j == maxIter - 1)
        {
            outputFile << "\n";
        }
        else
        {
            outputFile << ",";
        }
    }

    outputFile.close();

    // Open a CSV file and write to it
    outputFile.open("sinz_pixel3_conv_" + std::to_string(relaxation) + ".csv");


    for (size_t j = 0; j < maxIter; j++)
    {
        outputFile << pix3[j];

        if (j == maxIter - 1)
        {
            outputFile << "\n";
        }
        else
        {
            outputFile << ",";
        }
    }

    outputFile.close();

}

template<size_t intHeight>
void Presets::circleFluid(size_t maxIter, double resThreshold, double radius)
{
    // Create a Program Window
    sf::RenderWindow window(sf::VideoMode({ 1000, 1000 }), "Laplace Solver");

    // Set the sizes (one thick boundary, aspect 3:1)
    const size_t width = 3 * intHeight;
    const size_t height = intHeight + 2;

    // Set a physical pixel height == width
    // should make a total physical length of 2.0
    double pixelWidth = 2.0 / intHeight;

    // Create a Laplace Problem of size (width, height)
    ArrayProblemInterface<width, height> interface;

    // Resize elements to fit window
    sf::Vector2f windowSize{ window.getSize() };
    interface.onResize(windowSize);

    // Populate boundary conditions with the stream function U = y
    for (unsigned int i = 0; i < width; i++) // top edge
    {
        // The coordinates of the top edge in schematic coordinates is
        // half a pixel above y = 1
        double y = 1 + pixelWidth * 0.5;

        interface.array[i][height - 1] = y;
        interface.isFixed[i][height - 1] = true;
    }
    for (unsigned int i = 0; i < width; i++) // bottom edge
    {
        // The coordinates of the bottom edge in schematic coordinates is
        // half a pixel below y = -1
        double y = -1 - pixelWidth * 0.5;

        interface.array[i][0] = y;
        interface.isFixed[i][0] = true;
    }


    // Fill in a circle of radius 1 at the centre with naive pixelisation
    for (size_t i = 0; i < width; i++)
    {
        for (size_t j = 0; j < height; j++)
        {
            // Physical coordinates of pixels
            double y = -1 + (-0.5 + j) * pixelWidth;
            double x = -3 + (0.5 + i) * pixelWidth;

            // If within r of (0, 0)
            if (sqrt(pow(x, 2) + pow(y, 2)) <= radius)
            {
                std::pair<size_t, size_t> coords{ i, j };

                // Set a grounded boundary
                interface.setBoundary(coords, 0.0);
            }
        }
    }


    // Run iterations until the residuals are below threshold
    bool hasConverged = interface.solveToResidual(resThreshold, maxIter);

    std::cout << hasConverged << std::endl;


    // Open a CSV file and write to it
    std::ofstream outputFile;
    outputFile.open("circle_fluid_solution.csv");

    for (size_t i = 0; i < width; i++)
    {
        for (size_t j = 0; j < height; j++)
        {
            outputFile << interface.array[i][j];

            if (j == height - 1)
            {
                outputFile << "\n";
            }
            else
            {
                outputFile << ",";
            }
        }
    }

    outputFile.close();

    // Store the boundary also
    outputFile.open("circle_fluid_boundary.csv");

    for (size_t i = 0; i < width; i++)
    {
        for (size_t j = 0; j < height; j++)
        {
            outputFile << interface.isFixed[i][j];

            if (j == height - 1)
            {
                outputFile << "\n";
            }
            else
            {
                outputFile << ",";
            }
        }
    }

    outputFile.close();


    // Display the velocity field
    interface.drawStreamPlot = true;
    interface.calculateCurl();

    sf::Vector2f mousePos;

    // Loop whilst window still open
    while (window.isOpen())
    {
        // Dispatch any Events in the queue one by one by pollEvent()
        while (const std::optional event = window.pollEvent())
        {
            // Check to close the window
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            // Check if window resized
            if (const sf::Event::Resized* resize = event->getIf<sf::Event::Resized>())
            {
                // Find the new bottom right corner
                sf::Vector2f cornerCoords = sf::Vector2f(resize->size);

                // Construct bound box of everything contained within the window
                sf::FloatRect newBounds{ sf::Vector2f(), cornerCoords };

                // Expand the view
                window.setView(sf::View(newBounds));

                interface.onResize(cornerCoords);
            }

            else if (const sf::Event::MouseMoved* mouseMove = event->getIf<sf::Event::MouseMoved>())
            {
                // Get the current Mouse position in global coordinates
                // Only called when the mouse moves!
                mousePos = window.mapPixelToCoords(mouseMove->position);


                // Send to display handler
                interface.onMouseMove(mousePos);
            }
        }


        // Reset graphics buffer
        window.clear();
        // Draw objects
        window.draw(interface);
        // Show new frame
        window.display();
    }
}

template<size_t intHeight>
void Presets::squareFluid(size_t maxIter, double resThreshold)
{
    // Create a Program Window
    sf::RenderWindow window(sf::VideoMode({ 1000, 1000 }), "Laplace Solver");

    // Set the sizes (one thick boundary, aspect 3:1)
    const size_t width = 3 * intHeight;
    const size_t height = intHeight + 2;

    // Set a physical pixel height == width
    // should make a total physical length of 2.0
    double pixelWidth = 2.0 / intHeight;

    // Create a Laplace Problem of size (width, height)
    ArrayProblemInterface<width, height> interface;

    // Resize elements to fit window
    sf::Vector2f windowSize{ window.getSize() };
    interface.onResize(windowSize);

    // Populate boundary conditions with the stream function U = y
    for (unsigned int i = 0; i < width; i++) // top edge
    {
        // The coordinates of the top edge in schematic coordinates is
        // half a pixel above y = 1
        double y = 1 + pixelWidth * 0.5;

        interface.array[i][height - 1] = y;
        interface.isFixed[i][height - 1] = true;
    }
    for (unsigned int i = 0; i < width; i++) // bottom edge
    {
        // The coordinates of the bottom edge in schematic coordinates is
        // half a pixel below y = -1
        double y = -1 - pixelWidth * 0.5;

        interface.array[i][0] = y;
        interface.isFixed[i][0] = true;
    }


    // Fill in a square of radius 0.5 at the centre with naive pixelisation
    for (size_t i = 0; i < width; i++)
    {
        for (size_t j = 0; j < height; j++)
        {
            // Physical coordinates of pixels
            double y = -1 + (-0.5 + j) * pixelWidth;
            double x = -3 + (0.5 + i) * pixelWidth;

            // If within r = 0.5 of (0, 0)
            if (std::max(abs(x), abs(y)) <= 0.5)
            {
                std::pair<size_t, size_t> coords{ i, j };

                // Set a grounded boundary
                interface.setBoundary(coords, 0.0);
            }
        }
    }


    // Run iterations until the residuals are below threshold
    bool hasConverged = interface.solveToResidual(resThreshold, maxIter);

    std::cout << hasConverged << std::endl;


    // Open a CSV file and write to it
    std::ofstream outputFile;
    outputFile.open("square_fluid_solution.csv");

    for (size_t i = 0; i < width; i++)
    {
        for (size_t j = 0; j < height; j++)
        {
            outputFile << interface.array[i][j];

            if (j == height - 1)
            {
                outputFile << "\n";
            }
            else
            {
                outputFile << ",";
            }
        }
    }

    outputFile.close();

    // Store the boundary also
    outputFile.open("square_fluid_boundary.csv");

    for (size_t i = 0; i < width; i++)
    {
        for (size_t j = 0; j < height; j++)
        {
            outputFile << interface.isFixed[i][j];

            if (j == height - 1)
            {
                outputFile << "\n";
            }
            else
            {
                outputFile << ",";
            }
        }
    }

    outputFile.close();


    // Display the velocity field
    interface.drawStreamPlot = true;
    interface.calculateCurl();

    sf::Vector2f mousePos;

    // Loop whilst window still open
    while (window.isOpen())
    {
        // Dispatch any Events in the queue one by one by pollEvent()
        while (const std::optional event = window.pollEvent())
        {
            // Check to close the window
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            // Check if window resized
            if (const sf::Event::Resized* resize = event->getIf<sf::Event::Resized>())
            {
                // Find the new bottom right corner
                sf::Vector2f cornerCoords = sf::Vector2f(resize->size);

                // Construct bound box of everything contained within the window
                sf::FloatRect newBounds{ sf::Vector2f(), cornerCoords };

                // Expand the view
                window.setView(sf::View(newBounds));

                interface.onResize(cornerCoords);
            }

            else if (const sf::Event::MouseMoved* mouseMove = event->getIf<sf::Event::MouseMoved>())
            {
                // Get the current Mouse position in global coordinates
                // Only called when the mouse moves!
                mousePos = window.mapPixelToCoords(mouseMove->position);


                // Send to display handler
                interface.onMouseMove(mousePos);
            }
        }


        // Reset graphics buffer
        window.clear();
        // Draw objects
        window.draw(interface);
        // Show new frame
        window.display();
    }
}


template<size_t intHeight>
void Presets::neckedFluid(size_t maxIter, double resThreshold)
{
    // Create a Program Window
    sf::RenderWindow window(sf::VideoMode({ 1000, 1000 }), "Laplace Solver");

    // Set the sizes (one thick boundary, aspect 3:1)
    const size_t width = 3 * intHeight;
    const size_t height = intHeight + 2;

    // Set a physical pixel height == width
    // should make a total physical length of 2.0
    double pixelWidth = 2.0 / intHeight;

    // Create a Laplace Problem of size (width, height)
    ArrayProblemInterface<width, height> interface;

    // Resize elements to fit window
    sf::Vector2f windowSize{ window.getSize() };
    interface.onResize(windowSize);

    // Populate boundary conditions with the stream function U = y
    for (unsigned int i = 0; i < width; i++) // top edge
    {
        // The coordinates of the top edge in schematic coordinates is
        // half a pixel above y = 1
        double y = 1 + pixelWidth * 0.5;

        interface.array[i][height - 1] = y;
        interface.isFixed[i][height - 1] = true;
    }
    for (unsigned int i = 0; i < width; i++) // bottom edge
    {
        // The coordinates of the bottom edge in schematic coordinates is
        // half a pixel below y = -1
        double y = -1 - pixelWidth * 0.5;

        interface.array[i][0] = y;
        interface.isFixed[i][0] = true;
    }

    // index of about halfway in x
    size_t halfX = static_cast<size_t>(floor(width / 2));
    // size (integer) of about one third of the interior
    size_t thirdY = static_cast<size_t>(floor(intHeight / 3));

    // Fill in the bottom neck rectangle
    for (size_t i = halfX; i < width; i++)
    {
        for (size_t j = 0; j < thirdY; j++)
        {
            std::pair<size_t, size_t> coords{ i, j };

            // Set a boundary condition
            interface.setBoundary(coords, -1 - pixelWidth * 0.5);
        }
    }

    // Fill in the top neck rectangle
    for (size_t i = halfX; i < width; i++)
    {
        for (size_t j = 0; j < thirdY; j++)
        {
            std::pair<size_t, size_t> coords{ i, height-1 - j };

            // Set a boundary condition
            interface.setBoundary(coords, 1 + pixelWidth * 0.5);
        }
    }


    // Run iterations until the residuals are below threshold
    bool hasConverged = interface.solveToResidual(resThreshold, maxIter);

    std::cout << hasConverged << std::endl;


    // Open a CSV file and write to it
    std::ofstream outputFile;
    outputFile.open("neck_fluid_solution.csv");

    for (size_t i = 0; i < width; i++)
    {
        for (size_t j = 0; j < height; j++)
        {
            outputFile << interface.array[i][j];

            if (j == height - 1)
            {
                outputFile << "\n";
            }
            else
            {
                outputFile << ",";
            }
        }
    }

    outputFile.close();

    // Store the boundary also
    outputFile.open("neck_fluid_boundary.csv");

    for (size_t i = 0; i < width; i++)
    {
        for (size_t j = 0; j < height; j++)
        {
            outputFile << interface.isFixed[i][j];

            if (j == height - 1)
            {
                outputFile << "\n";
            }
            else
            {
                outputFile << ",";
            }
        }
    }

    outputFile.close();


    // Display the velocity field
    interface.drawStreamPlot = true;
    interface.calculateCurl();

    sf::Vector2f mousePos;

    // Loop whilst window still open
    while (window.isOpen())
    {
        // Dispatch any Events in the queue one by one by pollEvent()
        while (const std::optional event = window.pollEvent())
        {
            // Check to close the window
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            // Check if window resized
            if (const sf::Event::Resized* resize = event->getIf<sf::Event::Resized>())
            {
                // Find the new bottom right corner
                sf::Vector2f cornerCoords = sf::Vector2f(resize->size);

                // Construct bound box of everything contained within the window
                sf::FloatRect newBounds{ sf::Vector2f(), cornerCoords };

                // Expand the view
                window.setView(sf::View(newBounds));

                interface.onResize(cornerCoords);
            }

            else if (const sf::Event::MouseMoved* mouseMove = event->getIf<sf::Event::MouseMoved>())
            {
                // Get the current Mouse position in global coordinates
                // Only called when the mouse moves!
                mousePos = window.mapPixelToCoords(mouseMove->position);


                // Send to display handler
                interface.onMouseMove(mousePos);
            }
        }


        // Reset graphics buffer
        window.clear();
        // Draw objects
        window.draw(interface);
        // Show new frame
        window.display();
    }
}


template<size_t width, size_t height>
std::tuple<std::vector<double>, std::vector<double>, std::vector<double>> Presets::solve_laplace(std::array<std::array<double, height>, width>& init_psi, double alpha, size_t N_iter)
{

    // Create a Laplace Problem of size
    PoissonSolver<width, height> solver;


    // Create a boundary fixing boolean array
    // Def init to zeros
    std::array<std::array<bool, height>, width> isBoundary{};

    // Create a source density array (it is zero for Laplace)
    // Def init to zeros
    std::array<std::array<double, height>, width> charge{};

    // Link the solver to its mutable external data
    // Init-psi will be modified IN PLACE
    solver.setFixed(&isBoundary);
    solver.setCharge(&charge);
    solver.setValues(&init_psi);

    solver.setRelaxation(alpha);

    // Fix all the edges
    for (unsigned int i = 0; i < width; i++) // top edge
    {
        isBoundary[i][height - 1] = true;
    }
    for (unsigned int j = 0; j < height; j++) // right edge
    {
        isBoundary[width - 1][j] = true;
    }
    for (unsigned int i = 0; i < width - 1; i++) // bottom edge (no overcount)
    {
        isBoundary[i][0] = true;
    }
    for (unsigned int j = 1; j < height - 1; j++) // left edge
    {
        isBoundary[0][j] = true;
    }

    // set up empty storage vectors for pixel history
    std::vector<double> pix1, pix2, pix3;

    // Set up the pixel indices of three pixels, at about quarter way through the grid
    size_t j1 = static_cast<size_t>(floor(height / 4));
    size_t j2 = static_cast<size_t>(floor(height / 2));
    size_t j3 = static_cast<size_t>(floor(height * 3 / 4));

    // All track pixels have the same x
    size_t i = static_cast<size_t>(floor(width / 2));

    // Store the tracked pixel values
    pix1.push_back(init_psi[i][j1]);
    pix2.push_back(init_psi[i][j2]);
    pix3.push_back(init_psi[i][j3]);

    // Carry out N_iter iterations
    for (size_t n = 0; n < N_iter; n++)
    {
        solver.nextIteration();

        // Store the tracked pixel values
        pix1.push_back(init_psi[i][j1]);
        pix2.push_back(init_psi[i][j2]);
        pix3.push_back(init_psi[i][j3]);
    }


    return std::tuple<std::vector<double>, std::vector<double>, std::vector<double>>(pix1, pix2, pix3);
}

template<size_t width, size_t height>
void Presets::solve_poisson(std::array<std::array<double, height>, width>& init_psi, std::array<std::array<bool, height>, width>& fixed_psi, std::array<std::array<double, height>, width>& source)
{

    // Create a Poisson Problem of size
    PoissonSolver<width, height> solver;

    // Link the solver to its mutable external data
    // Init-psi will be modified IN PLACE
    solver.setFixed(&fixed_psi);
    solver.setCharge(&source);
    solver.setValues(&init_psi);

    // Run up to 500 iterations
    // Breaks out if residuals fall below 0.001
    solver.runToResidual(0.01, 500);
}
