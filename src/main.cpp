
#include <iostream> 
#include "matrix/matrixBenchmark.h"
#include "zimmer/exerciseFunctions.h"

int main(){
    
    //Exercise 7.1
    std::cout<<"Exercise 7.1: \n";
    runExerciseA(); 
    runExerciseB(); 
    runExerciseC();
    runExerciseD();
    runExerciseE();
   
    // Exercise 7.2
    std::vector<size_t> nValues = {64, 128, 256, 512, 1024, 2048, 4096};
    std::vector<unsigned int> seeds = {1234,4321,5678,8765};
    runExperiment(nValues, seeds); 

    return 0; 
}