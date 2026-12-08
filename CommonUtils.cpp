#include "CommonUtils.h"
#include <math.h>

float calculateDistance(int rssi) {
    // Convert RSSI to distance in meters using the formula
    float distance = pow(10, (27.55 - (20 * log10(2400)) + abs(rssi)) / 20);

    // Check for invalid distances
    if (distance < 0 || std::isnan(distance) || std::isinf(distance)) {
        return -1; // Return -1 if the distance is invalid
    }
    return distance; // Return the calculated distance
}
