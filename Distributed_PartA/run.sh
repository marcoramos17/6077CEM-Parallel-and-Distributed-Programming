#!/bin/bash


echo "========================================"
echo " Running Distributed_PartA (Particle Dist)"
echo "========================================"
mpirun --oversubscribe -np 4 ./main && cd ..

echo ""
echo "========================================"
echo " All parts complete."
echo "========================================"
