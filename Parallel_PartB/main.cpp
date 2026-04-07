#include <iostream>
#include <string>
#include <omp.h>
#include <vector>
#include <array>

// Array of vectors of particles with their respective coordinates
std::vector<int> particles[10] = {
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

int main() {
    // Seed the random number generator
    srand(time(0)); 
    
    // Particle Position Alteration initialization
    int PPA = 2;

    // Run the particle position alteration for 50 steps
    for (int step = 1; step <= 50; ++step) {
        // Print particles at steps 1, 25, and 50
        (step == 1 || step == 25 || step == 50) ? std::cout << "Step " << step << ":\n", printParticles() : void();

        // Parallelize the particle position alteration using OpenMP
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < std::size(particles); ++i) {
            // Perform particle position alteration
            for (int j = 0; j < particles[i].size(); ++j) {
                // Randomly decide to add or subtract PPA
                int alteration = (rand() % 2 == 0) ? PPA : -PPA;
                particles[i][j] += alteration;
            }
        }

        // Increment PPA by a random value between 1 and 5
        PPA += (rand() % 5) + 1;
    }

    return 0;
}
