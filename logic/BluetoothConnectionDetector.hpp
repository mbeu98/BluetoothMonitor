#pragma once
#include <windows.h>
#include <bluetoothapis.h>
#include <vector>
#include "../data_objects/Connection.hpp"
#include "../data_objects/Device.hpp"

class BluetoothConnectionDetector {
public:
    BluetoothConnectionDetector() = default;
    ~BluetoothConnectionDetector() = default;
    void detectConnections();
    Connection createConnection(const Device& device);
    std::vector<Connection> findActiveConnections(const std::vector<Device>& devices);
    std::vector<Connection> findDeactivatedConnections(std::vector<Connection>& activeConnections,const std::vector<Device>& devices);
    int searchDetectedConnection(const std::vector<Connection>& activeConnections,const Device& device);
    void finishActiveConnection(std::vector<Connection>& activeConnections,std::vector<Connection>& closedConnections,const Device& device,int index);
private:


};


