#include "flatMatrix.h"
#include <iostream>
#include <random>
#include <iomanip>

void FlatMatrix::printValues() const{
    std::cout << std::fixed << std::setprecision(3);
    for (std::size_t i = 0; i < rows_; ++i) {
        for (std::size_t j = 0; j < columns_;++j) {
            std::cout<<values_[i*rows_+j]<<"\t";
        }
    std::cout<<"\n"; 
    } 
}


FlatMatrix FlatMatrix::RNGflatMatrix(size_t rows, size_t columns, unsigned int seed){
    
    FlatMatrix RNGflatMatrix = FlatMatrix(rows, columns);  
    
    std::mt19937 gen(seed);   
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    
    for(int i = 0; i<columns*rows; i++){
        RNGflatMatrix.values_[i] = dist(gen); 
    }

    return RNGflatMatrix; 
}



double FlatMatrix::getSumByColumnIteration() const{
    double sum = 0; 
    for (std::size_t i = 0; i < rows_; ++i) {
        for (std::size_t j = 0; j < columns_;++j) {
            sum += values_[i * columns_ + j]; // Add j-th Element of i-th row 
        }   
    }   
    return sum; 
}

double FlatMatrix::getSumByRowIteration() const{
    double sum = 0; 
    for (std::size_t j = 0; j < columns_; ++j) {
        for (std::size_t i = 0; i < rows_;++i) {
            sum += values_[i * columns_ + j];
        }
    }
    return sum; 
}


