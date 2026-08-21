#include "BluetoothMonitor.hpp"


BluetoothMonitor::BluetoothMonitor(BluetoothAdapterFinder* adapterFinder, BluetoothDeviceScanner* deviceScanner, BluetoothConnectionDetector* connectionDetector, FileWriter* fileWriter) {
  this->adapterFinder = adapterFinder;
  this->deviceScanner = deviceScanner;
  this->connectionDetector = connectionDetector;

  adapters.reserve(5);
  allDevices.reserve(20);
  activeConnections.reserve(5);
  deactivatedConnections.reserve(5);

  this->fileWriter = fileWriter;

}



void BluetoothMonitor::start(){
  getAdapters();
  getDevices();
  getActiveConnections();
  std::for_each(activeConnections.begin(), activeConnections.end(), [](Connection& connection){connection.print();});
  std::for_each(activeConnections.begin(), activeConnections.end(), [&](Connection& connection){fileWriter->write(connection.toString());});
  //Hier muss noch was passieren
  //getDeactivatedConnections();



}

void BluetoothMonitor::getAdapters(){
  adapters = adapterFinder->findActiveAdapters();
}
void BluetoothMonitor::getDevices(){
  allDevices.clear();
  for (auto adapter : adapters) {
    auto devices = deviceScanner->scan(adapter.getHandle(),adapter.getAddr());
    allDevices.insert(allDevices.end(), devices.begin(), devices.end());
  }
}

void BluetoothMonitor::getActiveConnections(){
  activeConnections = connectionDetector->findActiveConnections(allDevices);
}
void BluetoothMonitor::getDeactivatedConnections(){
  deactivatedConnections = connectionDetector->findDeactivatedConnections(activeConnections, allDevices);
}
