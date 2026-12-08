#ifndef Multilateration_h
#define Multilateration_h

struct Position {
    float latitude;
    float longitude;
};

Position calculateLocation(float distance1, float distance2, float distance3, float lat1, float lon1, float lat2, float lon2, float lat3, float lon3);

#endif
