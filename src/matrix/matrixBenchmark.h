#ifndef MATRIXBENCHMARK_H
#define MATRIXBENCHMARK_H

#include <chrono>
#include <vector>

void runExperiment();





template <typename Func>
double measure(Func f) {
    auto start = std::chrono::high_resolution_clock::now();

    f();  // Funktion ausführen

    auto end = std::chrono::high_resolution_clock::now();

    return std::chrono::duration<double>(end - start).count();
}
#endif
