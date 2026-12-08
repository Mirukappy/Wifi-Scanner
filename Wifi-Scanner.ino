#include <WiFi.h>
#include "Multilateration.h"
#include "DistanceConverter.h" // Include the new header for distance conversion

// Function to print results
void printResults(Position pos) {
    Serial.println(F("Scan Results:"));
    Serial.print(F("Estimated Location: Lat: "));
    Serial.print(pos.latitude, 6); // Ensuring six decimal places for precision
    Serial.print(F(", Lon: "));
    Serial.println(pos.longitude, 6); // Ensuring six decimal places for precision
}

// Function to simulate distance based on RSSI value
float rssiToDistance(int rssi) {
    // This is a simple conversion for demonstration; you may want to refine this based on your environment.
    if (rssi == 0) {
        return -1; // Cannot determine distance
    }
    return pow(10, (27.55 - (20 * log10(2400)) + abs(rssi)) / 20); // Simplified distance calculation
}

void setup() {
    Serial.begin(115200);
    
    // WiFi Setup
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    delay(100);
    Serial.println(F("Scanning WiFi..."));
}

void loop() {
    static int resultCount = 0; // Counter for valid results

    Serial.println(F("Scanning WiFi..."));

    int n = WiFi.scanNetworks();
    Serial.print(F("Number of networks found: "));
    Serial.println(n);

    if (n >= 3) {
        // Get RSSI values and convert them to distances
        float dist1 = rssiToDistance(WiFi.RSSI(0));
        float dist2 = rssiToDistance(WiFi.RSSI(1));
        float dist3 = rssiToDistance(WiFi.RSSI(2));

        Serial.print(F("Distances (AP1, AP2, AP3): "));
        Serial.print(dist1);
        Serial.print(F(", "));
        Serial.print(dist2);
        Serial.print(F(", "));
        Serial.println(dist3);

        // Convert distances to real-world meters
        DistanceConverter converter;
        float realWorldDist1 = converter.convert(dist1);
        float realWorldDist2 = converter.convert(dist2);
        float realWorldDist3 = converter.convert(dist3);
        
        // Print the real-world distances
        Serial.print(F("Real World Distances (AP1, AP2, AP3): "));
        Serial.print(realWorldDist1);
        Serial.print(F(" m, "));
        Serial.print(realWorldDist2);
        Serial.print(F(" m, "));
        Serial.println(realWorldDist3);

        // Coordinates of APs (hardcoded)
        float lat1 = -7.275737823494899, lon1 = 112.7735415610330;
        float lat2 = -7.275737823494998, lon2 = 112.7735415610033;
        float lat3 = -7.275737823494989, lon3 = 112.7735415610303;

        // Calculate Position using Multilateration
        Position pos = calculateLocation(realWorldDist1, realWorldDist2, realWorldDist3, lat1, lon1, lat2, lon2, lat3, lon3);

        // Print results
        printResults(pos);
        resultCount++; // Increment the result count

        if (resultCount >= 5) { // Stop scanning after 5 results
            Serial.println(F("5 results found. Terminating loop."));
            while (true) {} // Infinite loop to halt further scanning
        }
    } else {
        Serial.println(F("Not enough networks found for position estimation."));
    }

    delay(5000); // Wait for 5 seconds before scanning again
}
