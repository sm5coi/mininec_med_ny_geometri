cmake_minimum_required(VERSION 3.16)

project(mininec_med_ny_geometri LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core)

add_executable(mininec_med_ny_geometri
  main.cpp
  geometry.cpp
  geometry.hpp
  frequency.hpp
  frequency.cpp
  vector.hpp
  ImpedanceMatrix.hpp
  ImpedanceMatrix.cpp
  kernel.hpp
  kernel.cpp




)
target_link_libraries(mininec_med_ny_geometri PRIVATE Qt${QT_VERSION_MAJOR}::Core)

include(GNUInstallDirs)
install(TARGETS mininec_med_ny_geometri
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
