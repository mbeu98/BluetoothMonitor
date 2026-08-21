//
// Created by mikab on 21.08.2026.
//

#include "BluetoothConnectionDetector.hpp"

#include "../utilities/Helperfunctions.hpp"

/**
 *
 * @param device information about a device
 * @return Connection with information about a connection
 */
Connection BluetoothConnectionDetector::createConnection(const Device& device){
    auto activeConnection = Connection(device.getAdapterAddr(),device.getDeviceAddr(),device.getLastUsed(),device.getLastUsed());
    return activeConnection;
}


/**
 * Finds active connections of a device with an adapter
 * Puts information about an active connection into the vector
 * @param devices the vector with devices
 * @return the vector with the Connection objects
 */
std::vector<Connection> BluetoothConnectionDetector::findActiveConnections(const std::vector<Device>& devices){
    std::vector<Connection> connections;
    for (const auto& device : devices) {
        if (device.getConnectedStatus() == true) {
            auto connection = createConnection(device);
            connections.emplace_back(connection);
        }
    }
    return connections;
}


/**
* Find bluetooth devices that are disconnected but were recently detected as connected
*/
std::vector<Connection> BluetoothConnectionDetector::findDeactivatedConnections(std::vector<Connection>& activeConnections,const std::vector<Device>& devices){
  std::vector<Connection> deactivatedConnections;
  for (const auto& device : devices) {
    if (device.getConnectedStatus() == false) {
      std::wcout << device.getName() << " is NOT CONNECTED" << '\n';
      int indexOfActiveConnection = searchDetectedConnection(activeConnections,device);
      std::cout << "index size_t: " << indexOfActiveConnection << '\n';
      if (indexOfActiveConnection > -1) {
          std::cout << "Connection found" << '\n';
          finishActiveConnection(activeConnections,deactivatedConnections,device,indexOfActiveConnection);
      }
    }
  }
  return deactivatedConnections;
}

/**
 *
 * @param activeConnections the vector of ConnectionInfos objects
 * @param device the current device
 * @param adapterBtAddr the bluetooth address of an adapter
 * @return the index of the object in the vector
 */
int BluetoothConnectionDetector::searchDetectedConnection(const std::vector<Connection>& activeConnections,const Device& device) {
    std::cout << " Index wird gesucht fur device: " << convertBtAddrToStr(device.getDeviceAddr()) << '\n';
    for (int index = 0; index < activeConnections.size(); index++) {
        if (activeConnections[index].getAdapterAddr() == device.getAdapterAddr() && activeConnections[index].getDeviceAddr() == device.getDeviceAddr()) {
            std::cout << " Index gefunden fur device " << convertBtAddrToStr(device.getDeviceAddr()) << '\n';
            std::cout << " Index " << index << '\n';
            return index;
        }
    }
    return -1;
}


/**
 * Updates the ConnectionInfo object and moves it to the closedConnection vector
 * @param activeConnections vector of active connections
 * @param closedConnections vector of closed connections
 * @param device current device object
 * @param index index of the vector to get the ConnectionInfo object to finish
 */
void BluetoothConnectionDetector::finishActiveConnection(std::vector<Connection>& activeConnections,std::vector<Connection>& closedConnections,const Device& device,int index) {
    auto connection = activeConnections.at(index);
    connection.setEndTime(device.getLastUsed());
    connection.calculateDifference();
    closedConnections.emplace_back(connection);
    activeConnections[index] = activeConnections.back();
    activeConnections.pop_back();
}