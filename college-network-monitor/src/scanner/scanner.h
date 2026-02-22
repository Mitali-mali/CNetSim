#ifndef SCANNER_H
#define SCANNER_H

#include <vector>
#include "device.h"

// Function to initialize sample network devices
void initializeDevices(std::vector<NetworkDevice>& devices);

// Function to simulate network scanning
void simulateNetworkScan(const std::vector<NetworkDevice>& devices);

#endif // SCANNER_H