#include "matrixBenchmark.h"
#include "flatMatrix.h"
#include "deepMatrix.h"

#include <iostream>
#include <algorithm>


void runExperiment(){
    std::vector<unsigned int> seeds = {1234,4321,5678,8765};
    std::vector<size_t> nValues = {64, 128, 256, 512, 1024, 2048, 4096, 8192};
    for(size_t n: nValues){
        
        std::vector<double> resultsFlatRow; 
        std::vector<double> resultsFlatColumns;
        std::vector<double> resultsDeepRow; 
        
        // Conduct measurements for every input seed
        for(unsigned int seed: seeds){
            
            resultsFlatRow.push_back(timeFlatMatrixRowIter(n, seed));
            resultsFlatColumns.push_back(timeFlatMatrixColumnIter(n,seed)); 
            resultsDeepRow.push_back(timeDeepMatrixRowIter(n, seed)); 

        } 

        // Get median of all Measurements for each category: 
        
        
        // Print out results


    }
}

double timeFlatMatrixRowIter(size_t n, unsigned int seed){

    FlatMatrix m = FlatMatrix::RNGflatMatrix(n,n,seed); 

    auto start = std::chrono::high_resolution_clock::now();

    m.getSumByRowIteration();

    auto end = std::chrono::high_resolution_clock::now();

    return std::chrono::duration<double>(end - start).count();


}


double timeFlatMatrixColumnIter(size_t n, unsigned int seed){

FlatMatrix m = FlatMatrix::RNGflatMatrix(n,n,seed); 

    auto start = std::chrono::high_resolution_clock::now();

    m.getSumByColumnIteration();

    auto end = std::chrono::high_resolution_clock::now();

    return std::chrono::duration<double>(end - start).count();


}


double timeDeepMatrixRowIter(size_t n, unsigned int seed){

    DeepMatrix m = DeepMatrix::RNGdeepMatrix(n,n,seed); 

    auto start = std::chrono::high_resolution_clock::now();

    m.getSumByRowIteration();

    auto end = std::chrono::high_resolution_clock::now();

    return std::chrono::duration<double>(end - start).count();

}

double getMedianOf(std::vector<double> list){
    std::sort(list.begin(), list.end()); 

    if (list.size() % 2 == 1) {
        return list[list.size() / 2];
    } else {
        return (list[list.size() / 2 - 1] + list[list.size() / 2]) / 2.0;
    }


}
