#include <iostream>
#include <string>
#include <omp.h>
#include <math.h>
#include <vector>
#include <array>

// Array of vectors of particles with their respective coordinates
std::vector<double> particles[10] = {
    {5, 14, 10},
    {7, -8, -14},
    {-2, 9, 8},
    {15, -6, 3},
    {12, 4, -5},
    {4, 20, 17},
    {-16, 5, -1},
    {-11, 3, 16},
    {3, 10, -19},
    {-16, 7, 4}
};

// Vector of vectors, used for storing distances
std::vector<std::vector<double>> distances(std::size(particles), std::vector<double>(3));

// Function to print the particles and their coordinates
void printParticles() {
    for (int i = 0; i < std::size(particles); ++i) {
        std::cout << "Particle [" << i << "]:\t";
        for (int j = 0; j < particles[i].size(); ++j) {
            std::cout << particles[i][j] << ",\t";
        }
        std::cout << std::endl;
    }
}

// Function to print the particles and their coordinates
void printDistances(int j) {
    for (int i = 0; i < std::size(distances); ++i) {
        std::cout << "Particle [" << i << "]:\t" <<
            particles[i][0] << ", " << particles[i][1] << ", " << particles[i][2] <<
            "\t\tDistance: " << distances[i][j] <<  std::endl;
    }
}

// Center point calculation
std::vector<double> calculateCenterPoint() {
    double x = 0, y = 0, z = 0;

    // Add up all x, y and z coordinates from all the particles in parallel using OpenMP
    #pragma omp parallel for reduction(+:x,y,z)
    for (int i = 0; i < std::size(particles); ++i) {
        x += particles[i][0];
        y += particles[i][1];
        z += particles[i][2];
    }

    x /= std::size(particles);
    y /= std::size(particles);
    z /= std::size(particles);
    
    return {x,y,z};
}

double calculateDistance(std::vector<double> startPoint, std::vector<double> endPoint) {
    return sqrt(
        pow((startPoint[0]-endPoint[0]),2) +
        pow((startPoint[1]-endPoint[1]),2) +
        pow((startPoint[2]-endPoint[2]),2)
    );
}


int main() {
    // Seed the random number generator
    srand(time(0)); 
    
    // Particle Position Alteration initialization
    int PPA = 2;

    // Calculate the Center Point
    std::vector<double> centerPoint = calculateCenterPoint();


    // Run the particle position alteration for 50 steps
    for (int step = 1; step <= 50; ++step) {
        
        // Store distances from each particle to the center point in parallel using OpenMP
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < std::size(particles); ++i) {
            // Store distance
            (step == 1) ? (distances[i][0] = calculateDistance(particles[i], centerPoint))
                : (step == 25) ? (distances[i][1] = calculateDistance(particles[i], centerPoint))
                : (step == 50) ? (distances[i][2] = calculateDistance(particles[i], centerPoint))
                : -1; 
        }

        // Print particles at steps 1, 25, and 50
        (step == 1) ? (std::cout << "Step " << step << ":\n", printDistances(0))
                : (step == 25) ? (std::cout << "\nStep " << step << ":\n", printDistances(1))
                : (step == 50) ? (std::cout << "\nStep " << step << ":\n", printDistances(2))
                : void();

        // Parallelize the particle position alteration using OpenMP
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < std::size(particles); ++i) {
            // Perform particle position alteration
            for (int j = 0; j < particles[i].size(); ++j) {
                // Calculate direction
                //std::cout << "PARTICLE " << i << "MOVING\n" << std::endl;
                (particles[i][j] > centerPoint[j]) ? particles[i][j] -= PPA
                : (particles[i][j] < centerPoint[j]) ? particles[i][j] += PPA
                : -1;
            }
        }

        // Increment PPA by a random value between 1 and 5
        PPA += (rand() % 5) + 1;
    }

    return 0;
}
