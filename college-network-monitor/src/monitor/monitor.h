#ifndef MONITOR_H
#define MONITOR_H

#include <vector>
#include "device.h"

class NetworkMonitor {
public:
    void startMonitoring(const std::vector<NetworkDevice>& devices);
    void updateDeviceStatus(NetworkDevice& device);
    void displayCurrentStatus(const std::vector<NetworkDevice>& devices);
};

#endif // MONITOR_H