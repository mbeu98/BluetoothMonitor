#include <algorithm>
#include "logic/BluetoothAdapterFinder.hpp"
#include "logic/BluetoothDeviceScanner.hpp"
#include "logic/BluetoothConnectionDetector.hpp"
#include <thread>
#include <chrono>
int main() {
    BluetoothAdapterFinder finder;
    BluetoothDeviceScanner deviceScanner;
    BluetoothConnectionDetector connectionDetector;

    auto closedConnections = connectionDetector.findDeactivatedConnections(activeConnections, allDevices);
    deactivatedConnections.insert(deactivatedConnections.end(), closedConnections.begin(), closedConnections.end());

    return 0;
}