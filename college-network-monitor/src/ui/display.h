#ifndef DISPLAY_H
#define DISPLAY_H

#include <iostream>
#include <vector>
#include "network/device.h"
#include "fault/faultdetection.h"

void displayStatus(const std::vector<NetworkDevice>& devices);
void displayFaultReport(const std::vector<NetworkDevice>& devices);
void displayTopology(const std::vector<NetworkDevice>& devices);

#endif // DISPLAY_H