# College Computer Network Working Model

This project simulates the monitoring of a college computer network. It includes features such as user authentication, network device management, topology management, network scanning, status monitoring, fault detection, and a user interface for displaying network information.

## Features

- **Login Module**: Handles user authentication to access the network monitoring system.
- **Network Device Model**: Represents network devices with properties such as ID, name, type, IP address, MAC address, status, and last seen time.
- **Network Topology Management**: Allows adding, removing, and retrieving devices in the network topology.
- **Network Scanning Simulation**: Simulates the initialization of network devices with sample data.
- **Status Monitoring**: Continuously monitors the status of devices and updates their last seen timestamps.
- **Fault Detection**: Identifies offline and warning devices and generates fault reports.
- **Display Panel**: Provides a user-friendly interface to display the current network status, fault reports, and device details.

## Project Structure

```
college-network-monitor
├── src
│   ├── main.cpp
│   ├── login
│   │   ├── login.h
│   │   └── login.cpp
│   ├── network
│   │   ├── device.h
│   │   ├── device.cpp
│   │   ├── topology.h
│   │   └── topology.cpp
│   ├── scanner
│   │   ├── scanner.h
│   │   └── scanner.cpp
│   ├── monitor
│   │   ├── monitor.h
│   │   └── monitor.cpp
│   ├── fault
│   │   ├── faultdetection.h
│   │   └── faultdetection.cpp
│   ├── ui
│   │   ├── display.h
│   │   └── display.cpp
│   └── utils
│       ├── logger.h
│       └── logger.cpp
├── include
│   └── config.h
├── CMakeLists.txt
└── README.md
```

## Compilation and Execution

To compile and run the project, follow these steps:

1. Create a build directory:
   ```
   mkdir build && cd build
   ```
2. Run CMake to configure the project:
   ```
   cmake ..
   ```
3. Compile the project:
   ```
   make
   ```
4. Run the application:
   ```
   ./college-network-monitor
   ```

## Requirements

Ensure you have CMake and g++ installed on your system to build and run the application.