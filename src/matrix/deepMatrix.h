#ifndef DEEPMATRIX_H
#define DEEPMATRIX_H

#include <vector>
#include <stdexcept>


class DeepMatrix{
    /**
     * Stores Values in a deep Matrix.  
     */ 
    
     public: 
    // ============================
    // CONSTRUCTOR 
    // ============================
    
    /**
     * Create a rows x columns deep Matrix containing only zeros. 
     */
    DeepMatrix(size_t rows, size_t columns){
        if (rows == 0 || columns == 0){
            throw std::invalid_argument("Number of rows and number of columns must be positive");
        }
        for(int i = 0; i<rows; i++){
            values_.push_back(std::vector<double>(columns));
            for(int j = 0; j< columns; j++){
                values_[i][j] = 0; 
            }
        }
    }

    
    // ============================
    // METHODS 
    // ============================
    
    /**
     * @brief Print all deep Matrix values to console. All matrix values are shown till two positions after dot.
     * Can be used for debugging purposes. 
     */
    void printValues() const; 

    /**
     * @brief Calculate sum of all numbers in matrix by iterating over rows. 
     */
    double getSumByRowIteration() const; 

    /**
     * @brief Returns a deepMatrix containing random Doubles between zero and one. 
     */
    static DeepMatrix RNGdeepMatrix(size_t rows, size_t columns, unsigned int seed); 


    private: 
    std::vector<std::vector<double>> values_;  


};

#endif




