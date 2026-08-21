cmake_minimum_required(VERSION 3.30)
project(BluetoothMonitor)

set(CMAKE_CXX_STANDARD 26)

add_executable(BluetoothMonitor utilities/DateTime.cpp utilities/Helperfunctions.cpp data_objects/Adapter.cpp data_objects/Device.cpp logic/BluetoothAdapterFinder.cpp logic/BluetoothDeviceScanner.cpp main.cpp)

target_link_libraries(BluetoothMonitor PRIVATE Bthprops)
