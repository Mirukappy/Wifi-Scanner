#include "DistanceConverter.h"
#include <math.h>

// Function to convert RSSI to real-world distance in meters
float DistanceConverter::convert(float rssi) {
    // Assuming n = 4 for indoor environments
    int n = 4;
    // A can be determined empirically or adjusted for accuracy; here we'll use a standard value
    float A = 27; // Example RSSI value at 1 meter
    return pow(10, ((A - rssi) / (10 * n))); // Distance formula
}
