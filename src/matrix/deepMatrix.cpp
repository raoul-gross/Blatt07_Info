#include "deepMatrix.h"

#include <iostream> 
#include <iomanip>
#include <random>

void DeepMatrix::printValues() const{
    std::cout << std::fixed << std::setprecision(3);
    for (std::size_t i = 0; i < values_.size(); i++) {
        for (std::size_t j = 0; j < values_[i].size();j++) {
            std::cout<<values_[i][j]<<"\t"; 
        }
    std::cout<<"\n"; 
    } 
} 

double DeepMatrix:: getSumByRowIteration() const{
    double sum = 0; 
    for(int i = 0; i<values_.size(); i++){
        for(int j = 0; j<values_[i].size(); j++){
            sum += values_[i][j]; 
        }
    }
    return sum; 
} 

DeepMatrix DeepMatrix::RNGdeepMatrix(size_t rows, size_t columns, unsigned int seed){
    DeepMatrix RNGdeepMatrix = DeepMatrix(rows, columns);  
    
    std::mt19937 gen(seed);   
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    for(int i = 0; i<RNGdeepMatrix.values_.size(); i++){
        for(int j = 0; j<RNGdeepMatrix.values_[i].size(); j++){
            RNGdeepMatrix.values_[i][j] = dist(gen); 
        }
    }
    
    return RNGdeepMatrix; 
} 


