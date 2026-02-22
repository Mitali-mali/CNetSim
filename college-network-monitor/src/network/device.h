struct NetworkDevice {
    int deviceID;
    std::string deviceName;
    std::string deviceType;
    std::string ipAddress;
    std::string macAddress;
    std::string status; // e.g., "online", "offline", "warning"
    std::string lastSeen; // timestamp of last seen
    std::vector<int> connectedDevices; // IDs of connected devices

    NetworkDevice(int id, const std::string& name, const std::string& type, 
                  const std::string& ip, const std::string& mac, 
                  const std::string& stat, const std::string& last)
        : deviceID(id), deviceName(name), deviceType(type), 
          ipAddress(ip), macAddress(mac), status(stat), lastSeen(last) {}
};