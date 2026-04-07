#!/bin/bash

echo "========================================"
echo " Building and Running C++ OpenMP Project"
echo "========================================"

echo ""
echo "--- Building Parallel_PartA ---"
cd Parallel_PartA && make -B && echo "Build OK" && cd ..

echo ""
echo "--- Building Parallel_PartB ---"
cd Parallel_PartB && make -B && echo "Build OK" && cd ..

echo ""
echo "--- Building Parallel_PartC ---"
cd Parallel_PartC && make -B && echo "Build OK" && cd ..

echo ""
echo "========================================"
echo " Running Parallel_PartA (Hello OpenMP)"
echo "========================================"
cd Parallel_PartA && ./main && cd ..

echo ""
echo "========================================"
echo " Running Parallel_PartB (Particle PPA)"
echo "========================================"
cd Parallel_PartB && ./main && cd ..

echo ""
echo "========================================"
echo " Running Parallel_PartC (Particle Dist)"
echo "========================================"
cd Parallel_PartC && ./main && cd ..

echo ""
echo "========================================"
echo " All parts complete."
echo "========================================"
