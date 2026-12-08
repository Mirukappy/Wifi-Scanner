#include "Multilateration.h"
#include <Arduino.h>
#include <math.h>

// Earth's radius in kilometers
const float EARTH_RADIUS = 6371.0;

// Calculate Position from 3 APs using multilateration
Position calculateLocation(float distance1, float distance2, float distance3, 
                           float lat1, float lon1, 
                           float lat2, float lon2, 
                           float lat3, float lon3) {
    // Step 1: Convert Latitude and Longitude to Radians
    float lat1_rad = lat1 * M_PI / 180.0;
    float lon1_rad = lon1 * M_PI / 180.0;
    float lat2_rad = lat2 * M_PI / 180.0;
    float lon2_rad = lon2 * M_PI / 180.0;
    float lat3_rad = lat3 * M_PI / 180.0;
    float lon3_rad = lon3 * M_PI / 180.0;

    // Step 2: Convert to Cartesian Coordinates
    float x0 = EARTH_RADIUS * cos(lat1_rad) * cos(lon1_rad);
    float y0 = EARTH_RADIUS * cos(lat1_rad) * sin(lon1_rad);
    float z0 = EARTH_RADIUS * sin(lat1_rad);
    
    float x1 = EARTH_RADIUS * cos(lat2_rad) * cos(lon2_rad);
    float y1 = EARTH_RADIUS * cos(lat2_rad) * sin(lon2_rad);
    float z1 = EARTH_RADIUS * sin(lat2_rad);
    
    float x2 = EARTH_RADIUS * cos(lat3_rad) * cos(lon3_rad);
    float y2 = EARTH_RADIUS * cos(lat3_rad) * sin(lon3_rad);
    float z2 = EARTH_RADIUS * sin(lat3_rad);

    // Step 3: Validate distances
    if (distance1 <= 0 || distance2 <= 0 || distance3 <= 0) {
        Serial.println("Invalid distances; must be positive.");
        return {nanf(""), nanf("")}; // Return NaN for both latitude and longitude
    }

    // Step 4: Convert distances from kilometers to Earth radii
    float r1 = distance1; // Distance in km
    float r2 = distance2; // Distance in km
    float r3 = distance3; // Distance in km

    // Step 5: Construct the Coordinate Matrix
    float p0[3] = {x0, y0, z0};
    float p1[3] = {x1, y1, z1};
    float p2[3] = {x2, y2, z2};

    // Step 6: Simplify coordinates (Translate coordinates so p0 is at the origin)
    float p1a[3] = {p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2]};
    float p2a[3] = {p2[0] - p0[0], p2[1] - p0[1], p2[2] - p0[2]};

    // Calculate distance from the origin to p1a
    float d = sqrt(p1a[0] * p1a[0] + p1a[1] * p1a[1] + p1a[2] * p1a[2]);
    
    // Prevent division by zero
    if (d == 0) {
        Serial.println("Error: Distance to p1 is zero; cannot calculate location.");
        return {nanf(""), nanf("")};
    }

    // Normalize p1a to get the unit vector
    float p1a_hat[3] = {p1a[0] / d, p1a[1] / d, p1a[2] / d};

    // Step 7: Rotate Points
    // Calculate I (X coordinate for p2a)
    float I = p1a_hat[0] * p2a[0] + p1a_hat[1] * p2a[1] + p1a_hat[2] * p2a[2];

    // Calculate length of p2a (to maintain the original distance)
    float p2a_length = sqrt(p2a[0] * p2a[0] + p2a[1] * p2a[1] + p2a[2] * p2a[2]);
    
    // Prevent negative square root
    if (p2a_length * p2a_length < I * I) {
        Serial.println("Error: Cannot compute J, the calculation is invalid.");
        return {nanf(""), nanf("")};
    }

    // Calculate J (Y coordinate for p2b)
    float J = sqrt(p2a_length * p2a_length - I * I); // Pythagorean theorem

    // Construct results using d, I, J (in Earth radii)
    Position result;

    // Calculate the final position in Earth radii
    float x = d; // Position along x-axis
    float y = I; // Position along y-axis
    float z = J; // Position along z-axis

    // Check the range of z before conversion
    if (z < -1.0 || z > 1.0) {
        Serial.println("Error: z value out of range for asin function.");
        return {nanf(""), nanf("")};
    }

    // Convert back to latitude and longitude (from Earth radii)
    result.latitude = (asin(z) * (180.0 / M_PI)) + lat1; // Adjust by reference latitude
    
    // Tweak the Longitude Calculation
    result.longitude = (atan2(y, x) * (180.0 / M_PI)) + lon1; // Use atan2(y, x) for a more accurate longitude

    // Normalize longitude to the range [-180, 180]
    if (result.longitude > 180.0) result.longitude -= 360.0;
    if (result.longitude < -180.0) result.longitude += 360.0;

    return result;
}
