#ifndef FLATMATRIX_H
#define FLATMATRIX_H

#include <vector>
#include <stdexcept>


class FlatMatrix{
    /**
     * Stores Values in a flat Matrix.  
     */ 

    public:   
    // ============================
    // CONSTRUCTOR
    // ============================
    /**
     * @brief Create a rows x columns flat Matrix containing only zeros.  
     */
    FlatMatrix(size_t rows, size_t columns):values_(rows*columns), rows_(rows), columns_(columns){
        if (rows == 0 || columns == 0){
            throw std::invalid_argument("Number of rows and number of columns must be positive");
        }
    }; 

    
    // ============================
    // METHODS
    // ============================
    /**
     * @brief Print all flat Matrix values to console. All matrix values are shown till two positions after dot.
     * Can be used for debugging purposes. 
     */
    void printValues() const; 

    /**
     * @brief Calculate sum of all numbers in matrix by iterating over rows. 
     */
    double getSumByRowIteration() const; 

    /**
     * @brief Calculate sum of all numbers in matrix by iterating over columns. 
     */
    double getSumByColumnIteration() const; 

    /**
     * @brief Returns a flatMatrix containing random Doubles between zero and one. 
     */
    static FlatMatrix RNGflatMatrix(size_t rows, size_t columns, unsigned int seed); 


    private: 
    std::vector<double> values_; 
    size_t rows_; 
    size_t columns_; 


};

#endif




