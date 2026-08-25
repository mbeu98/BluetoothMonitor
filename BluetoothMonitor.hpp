#pragma once
#include "logic/BluetoothAdapterFinder.hpp"
#include "logic/BluetoothDeviceScanner.hpp"
#include "logic/BluetoothConnectionDetector.hpp"
#include "utilities/FileWriter.hpp"
class BluetoothMonitor {
  public:
    BluetoothMonitor(BluetoothAdapterFinder* adapterFinder, BluetoothDeviceScanner* deviceScanner, BluetoothConnectionDetector* connectionDetector);
    BluetoothMonitor(BluetoothAdapterFinder* adapterFinder, BluetoothDeviceScanner* deviceScanner, BluetoothConnectionDetector* connectionDetector, FileWriter* fileWriter);
    BluetoothMonitor() = delete;
    ~BluetoothMonitor() = default;
    BluetoothMonitor(const BluetoothMonitor&) = delete;
    BluetoothMonitor& operator=(const BluetoothMonitor&) = delete;
    BluetoothMonitor(BluetoothMonitor&&) = delete;
    BluetoothMonitor& operator=(BluetoothMonitor&&) = delete;

    void start();

    std::vector<Adapter> getAdapters() const;
    std::vector<Device> getDevices() const;
    std::vector<Connection> getActiveConnections() const;
    std::vector<Connection> getFinishedConnections() const;



  private:
    BluetoothAdapterFinder* adapterFinder;
    BluetoothDeviceScanner* deviceScanner;
    BluetoothConnectionDetector* connectionDetector;

    std::vector<Adapter> adapters;
    std::vector<Device> devices;
    std::vector<Connection> activeConnections;
    std::vector<Connection> deactivatedConnections;

    void updateAdapters();
    void updateDevices();
    void updateConnections();
    void updateActiveConnections();
    void updateDeactivatedConnections();
    void writeOut();

    FileWriter* fileWriter;

};


