#include "faultdetection.h"
#include <iostream>
#include <vector>

void generateFaultReport(const std::vector<NetworkDevice>& devices) {
    std::cout << "Fault Report:\n";
    for (const auto& device : devices) {
        if (device.status == "offline") {
            std::cout << "Device ID: " << device.deviceID 
                      << ", Name: " << device.deviceName 
                      << " is offline.\n";
        } else if (device.status == "warning") {
            std::cout << "Device ID: " << device.deviceID 
                      << ", Name: " << device.deviceName 
                      << " has a warning status.\n";
        }
    }
}