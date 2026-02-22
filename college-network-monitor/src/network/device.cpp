#include "device.h"
#include <iostream>
#include <string>

NetworkDevice createDevice(const std::string& id, const std::string& name, const std::string& type, 
                           const std::string& ip, const std::string& mac) {
    NetworkDevice device;
    device.deviceID = id;
    device.deviceName = name;
    device.deviceType = type;
    device.ipAddress = ip;
    device.macAddress = mac;
    device.status = "Online"; // Default status
    device.lastSeen = time(nullptr); // Set to current time
    device.connectedDevices.clear(); // Initialize empty connected devices list
    return device;
}

void displayDeviceInfo(const NetworkDevice& device) {
    std::cout << "Device ID: " << device.deviceID << std::endl;
    std::cout << "Device Name: " << device.deviceName << std::endl;
    std::cout << "Device Type: " << device.deviceType << std::endl;
    std::cout << "IP Address: " << device.ipAddress << std::endl;
    std::cout << "MAC Address: " << device.macAddress << std::endl;
    std::cout << "Status: " << device.status << std::endl;
    std::cout << "Last Seen: " << ctime(&device.lastSeen);
    std::cout << "Connected Devices: " << device.connectedDevices.size() << std::endl;
}