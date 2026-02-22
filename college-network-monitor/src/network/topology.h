#ifndef TOPOLOGY_H
#define TOPOLOGY_H

#include <map>
#include <string>
#include "device.h"

class NetworkTopology {
public:
    void addDevice(const NetworkDevice& device);
    void removeDevice(const std::string& deviceID);
    NetworkDevice getDevice(const std::string& deviceID) const;
    void displayTopology() const;

private:
    std::map<std::string, NetworkDevice> devices;
};

#endif // TOPOLOGY_H