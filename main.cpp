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


    std::vector<Adapter> adapters = finder.findActiveAdapters();
    std::vector<Device> allDevices;
    std::vector<Connection> activeConnections;
    std::vector<Connection> deactivatedConnections;
    allDevices.reserve(20);
    for (auto adapter : adapters) {
        auto devices = deviceScanner.scan(adapter.getHandle(),adapter.getAddr());
        allDevices.insert(allDevices.end(), devices.begin(), devices.end());
    }
    //std::ranges::for_each(allDevices, [](Device& device) {device.print();});
    activeConnections = connectionDetector.findActiveConnections(allDevices);
    std::ranges::for_each(activeConnections, [](Connection& connection) {connection.print();});
    std::cout << "Go" << '\n';
    std::this_thread::sleep_for(std::chrono::seconds(10));

    allDevices.clear();
    for (auto adapter : adapters) {
        auto devices = deviceScanner.scan(adapter.getHandle(),adapter.getAddr());
        allDevices.insert(allDevices.end(), devices.begin(), devices.end());
    }

    auto closedConnections = connectionDetector.findDeactivatedConnections(activeConnections, allDevices);
    deactivatedConnections.insert(deactivatedConnections.end(), closedConnections.begin(), closedConnections.end());
    std::ranges::for_each(deactivatedConnections, [](Connection& connection) {connection.print();});

    return 0;
}