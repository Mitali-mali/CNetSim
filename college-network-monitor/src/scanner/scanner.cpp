#include "scanner.h"
#include <iostream>
#include <vector>
#include <string>

void initializeDevices(std::vector<NetworkDevice>& devices) {
    devices.push_back({"1", "Router", "Router", "192.168.1.1", "00:1A:2B:3C:4D:5E", "Online", "2023-10-01 10:00:00", {}});
    devices.push_back({"2", "Switch", "Switch", "192.168.1.2", "00:1A:2B:3C:4D:5F", "Online", "2023-10-01 10:00:00", {}});
    devices.push_back({"3", "PC", "Computer", "192.168.1.3", "00:1A:2B:3C:4D:60", "Online", "2023-10-01 10:00:00", {}});
    devices.push_back({"4", "Printer", "Printer", "192.168.1.4", "00:1A:2B:3C:4D:61", "Online", "2023-10-01 10:00:00", {}});
    
    std::cout << "Devices initialized successfully." << std::endl;
}