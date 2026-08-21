cmake_minimum_required(VERSION 3.30)
project(BluetoothMonitor)

set(CMAKE_CXX_STANDARD 26)

add_executable(BluetoothMonitor utilities/FileWriter.cpp utilities/DateTime.cpp utilities/Helperfunctions.cpp data_objects/Adapter.cpp data_objects/Device.cpp data_objects/Connection.cpp logic/BluetoothConnectionDetector.cpp logic/BluetoothAdapterFinder.cpp logic/BluetoothDeviceScanner.cpp BluetoothMonitor.cpp main.cpp)

target_link_libraries(BluetoothMonitor PRIVATE Bthprops)
