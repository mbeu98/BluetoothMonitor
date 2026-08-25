#include "BluetoothMonitor.hpp"

#include <thread>


BluetoothMonitor::BluetoothMonitor(BluetoothAdapterFinder* adapterFinder, BluetoothDeviceScanner* deviceScanner, BluetoothConnectionDetector* connectionDetector) {
  this->adapterFinder = adapterFinder;
  this->deviceScanner = deviceScanner;
  this->connectionDetector = connectionDetector;

  adapters.reserve(5);
  devices.reserve(20);
  activeConnections.reserve(5);
  deactivatedConnections.reserve(5);

  fileWriter = nullptr;

}
BluetoothMonitor::BluetoothMonitor(BluetoothAdapterFinder* adapterFinder, BluetoothDeviceScanner* deviceScanner, BluetoothConnectionDetector* connectionDetector, FileWriter* fileWriter) {
  this->adapterFinder = adapterFinder;
  this->deviceScanner = deviceScanner;
  this->connectionDetector = connectionDetector;

  adapters.reserve(5);
  devices.reserve(20);
  activeConnections.reserve(5);
  deactivatedConnections.reserve(5);

  this->fileWriter = fileWriter;

}


void BluetoothMonitor::start(){
  updateAdapters();
  updateDevices();
  updateConnections();
  writeOut();

}


/**
 * Updates the vector with the adapters
 */
void BluetoothMonitor::updateAdapters(){
  adapters = adapterFinder->findActiveAdapters();
}

/**
 * updates the vector with all devices over all adapters
 */
void BluetoothMonitor::updateDevices(){
  devices.clear();
  for (auto adapter : adapters) {
    auto current_devices = deviceScanner->scan(adapter.getHandle(),adapter.getAddr());
    devices.insert(devices.end(), current_devices.begin(), current_devices.end());
  }
}

/**
 * updates the vector with the currently active bluetooth connections
 */
void BluetoothMonitor::updateActiveConnections(){
  auto allActiveConnections = connectionDetector->findActiveConnections(devices);
  std::ranges::copy_if(allActiveConnections, std::back_inserter(activeConnections), [&](const Connection& connection){return !connection.isMember(activeConnections);});
}

/**
 * updates the vector with the bluetooth connections - those that were recognized as active connections before
 */
void BluetoothMonitor::updateDeactivatedConnections(){
  auto allDeactivatedConnections = connectionDetector->findDeactivatedConnections(activeConnections, devices);
  std::ranges::copy_if(allDeactivatedConnections, std::back_inserter(deactivatedConnections), [&](const Connection& connection){return !connection.isMember(activeConnections);});
}



std::vector<Adapter> BluetoothMonitor::getAdapters() const {return adapters;}
std::vector<Device> BluetoothMonitor::getDevices() const{return devices;}
std::vector<Connection> BluetoothMonitor::getActiveConnections() const{return activeConnections;}
std::vector<Connection> BluetoothMonitor::getFinishedConnections() const{return deactivatedConnections;}


/**
 * writes the bluetooth connections as a string into a file using the file writer
 */
void BluetoothMonitor::writeOut() {
  if (this->fileWriter != nullptr && !deactivatedConnections.empty()) {
    auto latestConnection = deactivatedConnections.back();
    fileWriter->write(latestConnection.toString());
  }
}


void BluetoothMonitor::updateConnections() {
  updateActiveConnections();
  updateDeactivatedConnections();
}