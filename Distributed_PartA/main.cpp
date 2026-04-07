#include <iostream>
#include <string>
#include <mpi.h>

int main() {
    MPI_Init(&argc, &argv);

    //
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);


    MPI_Finalize();
    return 0;
}