#include "matrixBenchmark.h"
#include "flatMatrix.h"
#include "deepMatrix.h"

#include <fstream>
#include <algorithm>


void runExperiment(std::vector<size_t> nValues, std::vector<unsigned int> seeds){
    
    std::ofstream csv("benchmark_results.csv");
    csv<<"# Seeds used for this runtime experiment: ";
    for(unsigned int seed: seeds){
        csv<<seed<<"  ";
    }
    csv<<"\n"; 


    csv << "Calculationtype,N,DataVolumeBytes,TimeSeconds,ReadRateGBs\n";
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

        // Get median of all Time Measurements for each CalculationCategory: 
        double medianFlatRow = getMedianOf(resultsFlatRow); 
        double medianFlatColumn = getMedianOf(resultsFlatColumns); 
        double medianDeepRow = getMedianOf(resultsDeepRow);  
        
        // Print out results
        double dataVolumeBites = n*n*sizeof(double);
        csv<<"FlatRow"<<","<<n<<","<<dataVolumeBites<<","<<medianFlatRow<<","<<dataVolumeBites/medianFlatRow<<"\n"; 
        csv<<"FlatColumn"<<","<<n<<","<<dataVolumeBites<<","<<medianFlatColumn<<","<<dataVolumeBites/medianFlatColumn<<"\n"; 
        csv<<"DeepRow"<<","<<n<<","<<dataVolumeBites<<","<<medianDeepRow<<","<<dataVolumeBites/medianDeepRow<<"\n"; 
        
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
