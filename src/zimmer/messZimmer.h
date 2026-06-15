#ifndef MESSZIMMER_H
#define MESSZIMMER_H

#include <string>

// Global counter for  copy and move operator 
int copy_count = 0;
int move_count = 0;

class MessZimmer {
public:
    std::string name;
    double squareMeters;

    // ============================
    // CONSTRUCTOR 
    // ============================

    /**
     * @brief Creates an empty room with no name and zero area.
     */
    MessZimmer() : name(""), squareMeters(0.0) {}

    /**
     * @brief Creates a room with the specified name and area.
     * @param n Name of the room.
     * @param qm Area of the room in square meters.
     */
    MessZimmer(const std::string& n, double qm)
        : name(n), squareMeters(qm) {}

    
    /**
     * @brief Copy constructor.
     *
     * Creates a copy of another room and increments the global copy counter.
     *
     * @param other Room object to copy from.
     */
    MessZimmer(const MessZimmer& other)
        : name(other.name), squareMeters(other.squareMeters) {
        ++copy_count;
    }

    /**
     * @brief Move assignment operator.
     *
     * Transfers all data from another room object and increments
     * the global move counter.
     *
     * @param other Room object to move from.
     * @return Reference to this object.
    */
    MessZimmer(MessZimmer&& other) noexcept
        : name(std::move(other.name)), squareMeters(other.squareMeters) {
        ++move_count;
    }

    // ============================
    // METHODS
    // ============================
        
    /**
     * @brief Copy assignment operator.
     *
     * Copies all data from another room object and increments
     * the global copy counter.
     *
     * @param other Room object to copy from.
     * @return Reference to this object.
     */
    MessZimmer& operator=(const MessZimmer& other) {
        if (this != &other) {
            name = other.name;
            squareMeters = other.squareMeters;
            ++copy_count;
        }
        return *this;
    }

    
    /**
     * @brief Move assignment operator.
     *
     * Transfers all data from another room object and increments
     * the global move counter.
     *
     * @param other Room object to move from.
     * @return Reference to this object.
     */
    MessZimmer& operator=(MessZimmer&& other) noexcept {
        if (this != &other) {
            name = std::move(other.name);
            squareMeters = other.squareMeters;
            ++move_count;
        }
        return *this;
    }

    /**
     * @brief Destroys the room object.
     */
    ~MessZimmer() {}
};
#endif