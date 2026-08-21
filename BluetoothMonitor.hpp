#pragma once
#include "logic/BluetoothAdapterFinder.hpp"
#include "logic/BluetoothDeviceScanner.hpp"
#include "logic/BluetoothConnectionDetector.hpp"
#include "utilities/FileWriter.hpp"
class BluetoothMonitor {
  public:
    BluetoothMonitor(BluetoothAdapterFinder* adapterFinder, BluetoothDeviceScanner* deviceScanner, BluetoothConnectionDetector* connectionDetector, FileWriter* fileWriter);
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

    FileWriter* fileWriter;

    void getAdapters();
    void getDevices();
    void getActiveConnections();
    void getDeactivatedConnections();

};


