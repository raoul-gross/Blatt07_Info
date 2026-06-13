
#include <iostream> 
#include "matrix/flatMatrix.h"
#include "matrix/deepMatrix.h"


int main(){

    FlatMatrix m = FlatMatrix::RNGflatMatrix(5,5,124); 
    std::cout<<"Das ist m:\n"; 
    m.printValues();  
    DeepMatrix n = DeepMatrix::RNGdeepMatrix(5,5,124);
    std::cout<<"Das ist n:\n"; 
    n.printValues(); 

    return 0; 
}