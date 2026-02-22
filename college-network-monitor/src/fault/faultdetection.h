#ifndef FAULTDETECTION_H
#define FAULTDETECTION_H

#include <vector>
#include "device.h"

struct FaultReport {
    std::vector<NetworkDevice> offlineDevices;
    std::vector<NetworkDevice> warningDevices;
};

FaultReport generateFaultReport(const std::vector<NetworkDevice>& devices);

#endif // FAULTDETECTION_H