#include "stdio.h"

typedef struct
{
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
    double timestamp;
} GPSData;

typedef union
{
    // LAP is 24-bits, 3 bytes
    int lap : 24;
    char uap;
    short nap;
    char data[6];
} BTAddress;
// GPS_EVENT is an enumeration that defines different GPS events
typedef enum
{
    POWER_ON,
    POWER_OFF,
    GPS_FIX,
    GPS_LOST,
    GPS_ERROR
} GPS_EVENT;
// POWER_OFF_REASON is an enumeration that defines reasons for power off
typedef enum
{
    POWER_OFF_NORMAL,
    POWER_OFF_LOW_BATTERY,
    POWER_OFF_USER_REQUEST,
    POWER_OFF_SYSTEM_ERROR
} POWER_OFF_REASON;

// GPS_ERROR_REASON is an enumeration that defines reasons for GPS errors
typedef enum
{
    GPS_ERROR_NO_SIGNAL,
    GPS_ERROR_TIMEOUT,
    GPS_ERROR_HARDWARE_FAILURE,
    GPS_ERROR_UNSUPPORTED_VERSION
}GPS_ERROR_CODE;

typedef struct
{
    GPS_EVENT event;
    // Data associated with the event
    union
    {
        // Power on event data
        struct
        {
            POWER_OFF_REASON reason;
        } PowerOffEventData_t;
        // GPS fix event data
        struct
        {
            double latitude;
            double longitude;
            double altitude;
            double speed;
            double timestamp;
        } GPSFixEventData_t;
        // GPS Error event data
        struct
        {
            GPS_ERROR_CODE error;
        } GPSErrorEventData_t;
    } eventData;

} GPSEvent_t;

BTAddress getBluetoothAddress(char address[])
{
    BTAddress btAddress;
    for (int i = 0; i < 6; i++)
    {
        btAddress.data[i] = address[i];
    }
    return btAddress;
}

void sendGpsFixEvent(long latitude, long longitude, long altitude, long speed, long timestamp)
{
    GPSEvent_t gpsEvent;
    gpsEvent.event = GPS_FIX;
    gpsEvent.eventData.GPSFixEventData_t.latitude = latitude;
    gpsEvent.eventData.GPSFixEventData_t.longitude = longitude;
    gpsEvent.eventData.GPSFixEventData_t.altitude = altitude;
    gpsEvent.eventData.GPSFixEventData_t.speed = speed;
    gpsEvent.eventData.GPSFixEventData_t.timestamp = timestamp;

    // Here you would typically send the event to a handler or process it
}

void handleGpsEvent(GPSEvent_t gpsEvent)
{
    switch (gpsEvent.event)
    {
    case POWER_ON:
        // Handle power on event
        printf("Power On Event:\n");
        break;
    case POWER_OFF:
        // Handle power off event
        printf("Power Off Event:\n");
        printf("Reason: %d\n", gpsEvent.eventData.PowerOffEventData_t.reason);
        break;
    case GPS_FIX:
        // Process GPS fix
        printf("GPS Fix Event:\n");
        printf("Latitude: %.4f\n", gpsEvent.eventData.GPSFixEventData_t.latitude);
        printf("Longitude: %.4f\n", gpsEvent.eventData.GPSFixEventData_t.longitude);
        printf("Altitude: %.2f m\n", gpsEvent.eventData.GPSFixEventData_t.altitude);
        printf("Speed: %.2f m/s\n", gpsEvent.eventData.GPSFixEventData_t.speed);
        printf("Timestamp: %.1f\n", gpsEvent.eventData.GPSFixEventData_t.timestamp);        
        break;
    case GPS_LOST:
        // Handle GPS lost event
        break;
    case GPS_ERROR:
        // Handle GPS error event
        break;
    default:
        // Unknown event
        break;
    }
}

int main()
{
    GPSData gps = {37.7749, -122.4194, 30.0, 15.0, 180.0, 1622547800.0};

    printf("GPS Data:\n");
    printf("Latitude: %.4f\n", gps.latitude);
    printf("Longitude: %.4f\n", gps.longitude);
    printf("Altitude: %.2f m\n", gps.altitude);
    printf("Speed: %.2f m/s\n", gps.speed);
    printf("Heading: %.2f degrees\n", gps.heading);
    printf("Timestamp: %.1f\n", gps.timestamp);

    char address[6] = {0x0a, 0xc2, 0xf3, 0xb4, 0x05, 0x09};
    BTAddress btAddress = getBluetoothAddress(address);
    printf("Bluetooth Address:\n");
    // Displaying the values of LAP, UAP, and NAP
    printf("LAP: %d\n", btAddress.lap);
    printf("UAP: %d\n", btAddress.uap);
    printf("NAP: %d\n", btAddress.nap);

    return 0;
}