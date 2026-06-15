#include <iostream>
#include <memory>
#include <vector>
#include <array>
#include <chrono>
#include <string>
#include <algorithm> 

#include "messZimmer.h"
#include "Zimmer.h"
#include "exerciseFunctions.h"



/// Helper function: measure time in nanoseconds
template<typename Func>
double measureTime_ns(Func&& f, int repetitions = 5) {
    std::vector<double> times;
    for (int i = 0; i < repetitions; ++i) {
        auto start = std::chrono::high_resolution_clock::now();
        f();
        auto end = std::chrono::high_resolution_clock::now();
        times.push_back(
            std::chrono::duration<double, std::nano>(end - start).count()
        );
    }
    // return median
    std::sort(times.begin(), times.end());
    return times[repetitions / 2];
}

// EXERCISE a)

void runExerciseA() {
    std::cout << "\n EXERCISE a)\n\n";

    // 1. Local variable (stack)
    std::cout << ">> Local variable (stack):\n";
    Zimmer lokal("Living room", 25.0);
    std::cout << "   -> Lives until end of scope (stack, automatic).\n\n";

    // 2. new (raw heap pointer)
    std::cout << ">> new / delete (raw heap pointer):\n";
    Zimmer* roh = new Zimmer("Kitchen", 15.0);
    std::cout << "   -> Lives until explicit delete (heap, manual).\n";
    delete roh;
    std::cout << "\n";

    // 3. std::make_unique (smart pointer, heap)
    std::cout << ">> std::make_unique (unique_ptr, heap):\n";
    auto uptr = std::make_unique<Zimmer>("Bedroom", 18.0);
    std::cout << "   unique_ptr address (pointer itself): " << &uptr << "\n";
    std::cout << "   -> Lives until unique_ptr leaves scope (automatic).\n\n";

    // 4. static local variable
    std::cout << ">> static local variable:\n";
    {
        static Zimmer stat("Hallway", 8.0);
        std::cout << "   -> Lives until program end (static storage).\n";
    }
    std::cout << "   (static object still exists even after leaving block)\n\n";

    std::cout << ">> Cleanup (end of exercise_a):\n";
    // lokal and uptr are destroyed here; stat only at program end
}

// EXERCISE b)

void runExerciseB() {
    std::cout << "\n EXERCISE b) (N=100000)\n\n";
    const int N = 100000;

    // 1. new / delete per object
    double t_new = measureTime_ns([&]() {
        for (int i = 0; i < N; ++i) {
            MessZimmer* p = new MessZimmer("x", 10.0);
            delete p;
        }
    });

    // 2. std::make_unique per object
    double t_unique = measureTime_ns([&]() {
        for (int i = 0; i < N; ++i) {
            auto p = std::make_unique<MessZimmer>("x", 10.0);
        }
    });

    // 3. std::vector without reserve
    double t_vec_nores = measureTime_ns([&]() {
        std::vector<MessZimmer> vec;
        for (int i = 0; i < N; ++i) {
            vec.emplace_back("x", 10.0);
        }
    });

    // 4. std::vector with reserve
    double t_vec_res = measureTime_ns([&]() {
        std::vector<MessZimmer> vec;
        vec.reserve(N);
        for (int i = 0; i < N; ++i) {
            vec.emplace_back("x", 10.0);
        }
    });

    std::cout << std::fixed;
    std::cout << "  new/delete per object       (median): "
              << t_new / N       << " ns/object\n";
    std::cout << "  make_unique per object      (median): "
              << t_unique / N    << " ns/object\n";
    std::cout << "  vector without reserve      (median): "
              << t_vec_nores / N << " ns/object\n";
    std::cout << "  vector with reserve         (median): "
              << t_vec_res / N   << " ns/object\n";
}

// EXERCISE c)

void runExerciseC() {
    std::cout << "\n EXERCISE c)\n\n";
    const int N = 100000;

    // --- Without reserve ---
    std::cout << "--- vector<MessZimmer> WITHOUT reserve ---\n";
    {
        std::vector<MessZimmer> vec;
        void* last_data = nullptr;
        int reallocations = 0;

        std::cout << "Before:   &vec=" << &vec
                  << "  data()=" << vec.data()
                  << "  capacity=" << vec.capacity() << "\n";

        for (int i = 0; i < N; ++i) {
            vec.emplace_back("x", 1.0);
            if (vec.data() != last_data) {
                ++reallocations;
                last_data = vec.data();
            }
        }

        std::cout << "After:    &vec=" << &vec
                  << "  data()=" << vec.data()
                  << "  capacity=" << vec.capacity() << "\n";
        std::cout << "Number of data() changes (reallocations): "
                  << reallocations << "\n\n";
    }

    // --- With reserve ---
    std::cout << "--- vector<MessZimmer> WITH reserve(" << N << ") ---\n";
    {
        std::vector<MessZimmer> vec;
        vec.reserve(N);
        void* last_data = vec.data();
        int reallocations = 0;

        std::cout << "Before:   &vec=" << &vec
                  << "  data()=" << vec.data()
                  << "  capacity=" << vec.capacity() << "\n";

        for (int i = 0; i < N; ++i) {
            vec.emplace_back("x", 1.0);
            if (vec.data() != last_data) {
                ++reallocations;
                last_data = vec.data();
            }
        }

        std::cout << "After:    &vec=" << &vec
                  << "  data()=" << vec.data()
                  << "  capacity=" << vec.capacity() << "\n";
        std::cout << "Number of data() changes (reallocations): "
                  << reallocations << "\n\n";
    }
}

// EXERCISE d)
void runExerciseD() {
    std::cout << "\n EXERCISE d) \n\n";
    const int N = 100000;

    // --- Without reserve ---
    copy_count = 0; move_count = 0;
    {
        std::vector<MessZimmer> vec;
        for (int i = 0; i < N; ++i) {
            vec.emplace_back("x", 1.0);
        }
    }
    std::cout << "vector WITHOUT reserve (N=" << N << "):\n"
              << "  Copies: " << copy_count
              << "  Moves:  " << move_count << "\n";

    // --- With reserve ---
    copy_count = 0; move_count = 0;
    {
        std::vector<MessZimmer> vec;
        vec.reserve(N);
        for (int i = 0; i < N; ++i) {
            vec.emplace_back("x", 1.0);
        }
    }
    std::cout << "vector WITH reserve (N=" << N << "):\n"
              << "  Copies: " << copy_count
              << "  Moves:  " << move_count << "\n\n";
}

// EXERCISE e)
void runExerciseE() {
    std::cout << "\n EXERCISE e) \n\n";

    std::cout << "sizeof(MessZimmer) = " << sizeof(MessZimmer) << " bytes\n";

    // Safe test with small N (stack):
    {
        constexpr int N_SMALL = 1000;
        std::array<MessZimmer, N_SMALL> arr_small;
        std::cout << "std::array<MessZimmer, " << N_SMALL << ">: OK\n"
                  << "  Stack usage: " << sizeof(arr_small) << " bytes\n";
    }

    // Medium test:
    {
        constexpr int N_MEDIUM = 50000;
        std::array<MessZimmer, N_MEDIUM> arr_medium;
        std::cout << "std::array<MessZimmer, " << N_MEDIUM << ">: OK\n"
                  << "  Stack usage: " << sizeof(arr_medium) << " bytes\n";
    }
}