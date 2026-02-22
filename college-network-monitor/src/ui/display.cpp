#include "display.h"
#include <iostream>
#include <vector>
#include "../network/device.h"
#include "../fault/faultdetection.h"

void displayStatus(const std::vector<NetworkDevice>& devices) {
    std::cout << "Network Status:\n";
    for (const auto& device : devices) {
        std::cout << "Device ID: " << device.deviceID << "\n"
                  << "Name: " << device.deviceName << "\n"
                  << "Type: " << device.deviceType << "\n"
                  << "IP Address: " << device.ipAddress << "\n"
                  << "MAC Address: " << device.macAddress << "\n"
                  << "Status: " << (device.status ? "Online" : "Offline") << "\n"
                  << "Last Seen: " << device.lastSeen << "\n"
                  << "Connected Devices: " << device.connectedDevices.size() << "\n\n";
    }
}

void displayFaultReport(const std::vector<NetworkDevice>& devices) {
    std::cout << "Fault Report:\n";
    for (const auto& device : devices) {
        if (!device.status) {
            std::cout << "Device ID: " << device.deviceID << " is Offline.\n";
        }
    }
    std::cout << "\n";
}

void displayTopology(const std::vector<NetworkDevice>& devices) {
    std::cout << "Network Topology:\n";
    for (const auto& device : devices) {
        std::cout << "Device ID: " << device.deviceID << " - " << device.deviceName << "\n";
    }
    std::cout << "\n";
}