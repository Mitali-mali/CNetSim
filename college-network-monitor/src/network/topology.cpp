#include "topology.h"
#include <iostream>
#include <map>
#include <string>

class NetworkTopology {
private:
    std::map<std::string, NetworkDevice> devices;

public:
    void addDevice(const NetworkDevice& device) {
        devices[device.deviceID] = device;
        std::cout << "Device added: " << device.deviceName << std::endl;
    }

    void removeDevice(const std::string& deviceID) {
        if (devices.erase(deviceID)) {
            std::cout << "Device removed: " << deviceID << std::endl;
        } else {
            std::cout << "Device not found: " << deviceID << std::endl;
        }
    }

    NetworkDevice getDevice(const std::string& deviceID) {
        return devices[deviceID];
    }

    void displayTopology() {
        std::cout << "Current Network Topology:" << std::endl;
        for (const auto& pair : devices) {
            const NetworkDevice& device = pair.second;
            std::cout << "ID: " << device.deviceID 
                      << ", Name: " << device.deviceName 
                      << ", Type: " << device.deviceType 
                      << ", IP: " << device.ipAddress 
                      << ", MAC: " << device.macAddress 
                      << ", Status: " << device.status 
                      << std::endl;
        }
    }
};