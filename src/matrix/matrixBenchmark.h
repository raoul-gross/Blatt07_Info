#ifndef MATRIXBENCHMARK_H
#define MATRIXBENCHMARK_H

#include <chrono>
#include <vector>

/**
 * @brief Runs a performance benchmark on different matrix representations and
 *        access patterns.
 *
 * This function evaluates three types of matrix traversal:
 *   - FlatRow:    row-major iteration over a flat, contiguous 1D array
 *   - FlatColumn: column-major iteration over the same flat 1D array
 *   - DeepRow:    row-major iteration over a vector-of-vectors (deep matrix)
 *
 * The CSV output includes: CalculationType, N, DataVolumeBytes,
 * TimeSeconds, and ReadRateGBs.
 * 
 * @param nValues:  A list of matrix dimensions N for which N×N matrices
 *                will be generated and benchmarked.
 * @param seeds: A list of seeds used to initialize the matrices and to ensure reproducibility.
 */

void runExperiment(std::vector<size_t> nValues, std::vector<unsigned int> seeds);

/**
 * @brief Measures the runtime of row-major iteration on a flat matrix.
 *
 * @param n     Matrix dimension (N×N).
 * @param seed  Random seed used to initialize the matrix.
 * @return Execution time in seconds.
 */
double timeFlatMatrixRowIter(size_t n, unsigned int seed);

/**
 * @brief Measures the runtime of column-major iteration on a flat matrix.
 *
 * @param n     Matrix dimension (N×N).
 * @param seed  Random seed used to initialize the matrix.
 * @return Execution time in seconds.
 */
double timeFlatMatrixColumnIter(size_t n, unsigned int seed);

/**
 * @brief Measures the runtime of row-major iteration on a deep matrix
 *        (vector-of-vectors representation).
 *
 * @param n     Matrix dimension (N×N).
 * @param seed  Random seed used to initialize the matrix.
 * @return Execution time in seconds.
 */
double timeDeepMatrixRowIter(size_t n, unsigned int seed);

/**
 * @brief Computes the median value of a list of measurements.
 *
 * @param list  A vector of numeric measurement values.
 * @return Median of the input values.
 */
double getMedianOf(std::vector<double> list);
#endif
