#include <iostream>
#include <string>
#include <mpi.h>
#include <sys/sysinfo.h>
#include <unistd.h>     // gethostname, sysconf
#include <fstream>      // ifstream

float getClockSpeed() {
    std::ifstream cpuinfo("/proc/cpuinfo");
    std::string line;
    while (std::getline(cpuinfo, line)) {
        if (line.find("cpu MHz") != std::string::npos) {
            size_t pos = line.find(':');
            if (pos != std::string::npos) {
                return std::stof(line.substr(pos + 1));
            }
        }
    }
    return 0.0f;
}

void displayStats(int rank, int size) {
    // Hostname
    char hostname[256];
    gethostname(hostname, sizeof(hostname));

    // Cores
    long cores = sysconf(_SC_NPROCESSORS_ONLN);

    // RAM (GB)
    struct sysinfo info;
    sysinfo(&info);
    long ramGB = info.totalram / (1024L * 1024L * 1024L);

    // Clock speed
    float clockSpeed = getClockSpeed();

    // Ordered printing by rank
    for (int i = 0; i < size; i++) {
        if (rank == i) {
            std::cout << "Node " << rank << ": " << hostname << std::endl;
            std::cout << "  Cores: " << cores << std::endl;
            std::cout << "  Clock Speed: " << clockSpeed << " MHz" << std::endl;
            std::cout << "  RAM: " << ramGB << " GB" << std::endl;
        }
        MPI_Barrier(MPI_COMM_WORLD);
    }
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        std::cout << "Total nodes: " << size << std::endl;
    }

    displayStats(rank, size);

    MPI_Finalize();
    return 0;
}
