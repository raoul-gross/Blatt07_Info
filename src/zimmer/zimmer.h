#ifndef ZIMMER_H
#define ZIMMER_H

#include <string> 
#include <iostream> 

struct Zimmer {
    // Simulates a room.

    std::string name;
    double squareMeters;

    Zimmer(const std::string& n, double qm) : name(n), squareMeters(qm) {
        std::cout << "[Zimmer] Constructor: " << name
                  << " (" << squareMeters << " m^2)"
                  << "  Adress: " << this << "\n";
    }

    ~Zimmer() {
        std::cout << "[Zimmer] Destructor:  " << name
                  << "  Adress: " << this << "\n";
    }
};

#endif