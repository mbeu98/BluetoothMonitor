#include <algorithm>
#include "logic/BluetoothAdapterFinder.hpp"
#include "logic/BluetoothDeviceScanner.hpp"
#include "logic/BluetoothConnectionDetector.hpp"
#include "utilities/FileWriter.hpp"
#include "BluetoothMonitor.hpp"
#include <thread>
#include <chrono>
int main() {
    BluetoothAdapterFinder finder;
    BluetoothDeviceScanner deviceScanner;
    BluetoothConnectionDetector connectionDetector;
    FileWriter fileWriter("ActiveBluetoothConnections");

    BluetoothMonitor monitor(&finder, &deviceScanner, &connectionDetector, &fileWriter);
    monitor.start();



    return 0;
}