#pragma once
#include "logic/BluetoothAdapterFinder.hpp"
#include "logic/BluetoothDeviceScanner.hpp"
#include "logic/BluetoothConnectionDetector.hpp"
class BluetoothMonitor {
  public:
    BluetoothMonitor(BluetoothAdapterFinder* adapterFinder, BluetoothDeviceScanner* deviceScanner, BluetoothConnectionDetector* connectionDetector);
    BluetoothMonitor() = delete;
    ~BluetoothMonitor() = default;
    BluetoothMonitor(const BluetoothMonitor&) = delete;
    BluetoothMonitor& operator=(const BluetoothMonitor&) = delete;
    BluetoothMonitor(BluetoothMonitor&&) = delete;
    BluetoothMonitor& operator=(BluetoothMonitor&&) = delete;

    void start();
  private:
    BluetoothAdapterFinder* adapterFinder;
    BluetoothDeviceScanner* deviceScanner;
    BluetoothConnectionDetector* connectionDetector;

    std::vector<Adapter> adapters;
    std::vector<Device> allDevices;
    std::vector<Connection> activeConnections;
    std::vector<Connection> deactivatedConnections;

    void getAdapters();
    void getDevices();
    void getActiveConnections();
    void getDeactivatedConnections();

};


