#include <iostream>
#include <string>
#include <omp.h>

int main() {
    std::string message = "Hello, OpenMP!";
    
    // Parallel for loop with static scheduling and shared message variable
    #pragma omp parallel for schedule(static) shared(message)
    for (int i = 0; i < 10; ++i)
    {
            std::cout << message << " - " << omp_get_thread_num() << std::endl;
    }

    return 0;
}