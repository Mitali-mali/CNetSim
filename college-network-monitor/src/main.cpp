#include <iostream>
#include "login/login.h"
#include "network/topology.h"
#include "scanner/scanner.h"
#include "monitor/monitor.h"
#include "ui/display.h"

int main() {
    // User login
    if (!loginUser()) {
        std::cout << "Login failed. Exiting application." << std::endl;
        return 1;
    }

    // Initialize network devices
    initializeDevices();

    // Display network topology
    displayTopology();

    // Start monitoring loop
    startMonitoring();

    return 0;
}