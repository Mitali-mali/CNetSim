#ifndef CONFIG_H
#define CONFIG_H

// Configuration constants for the College Computer Network Working Model

const int MAX_DEVICES = 100; // Maximum number of devices in the network
const int MAX_LOGIN_ATTEMPTS = 3; // Maximum login attempts allowed
const int MONITOR_INTERVAL = 5; // Monitoring interval in seconds

// Network device types
enum DeviceType {
    ROUTER,
    SWITCH,
    COMPUTER,
    PRINTER,
    SERVER
};

// Status codes for devices
enum DeviceStatus {
    ONLINE,
    OFFLINE,
    WARNING
};

#endif // CONFIG_H