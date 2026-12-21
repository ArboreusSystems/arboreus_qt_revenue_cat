cmake_minimum_required(VERSION 3.30)

project(ArevenueCatQMLDemo)

set(QT_QML_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/qml)
set(QML_IMPORT_PATH ${QT_QML_OUTPUT_DIRECTORY} CACHE STRING "" FORCE)

set(${A_PREFIX}_GLOBAL_CONF "${CMAKE_CURRENT_SOURCE_DIR}/../RevenueCat.conf.cmake")
if(EXISTS ${${A_PREFIX}_GLOBAL_CONF})
    include(${${A_PREFIX}_GLOBAL_CONF})
    message(STATUS "Added global configuration file: " ${${A_PREFIX}_GLOBAL_CONF})
else()
    message(FATAL_ERROR "No global configuration file: " ${${A_PREFIX}_GLOBAL_CONF})
endif()

find_package(Qt6 REQUIRED COMPONENTS Core)

add_subdirectory(ACMake)
add_subdirectory(ALogger)
add_subdirectory(ARevenueCat)
add_subdirectory(ARevenueCatQML)
add_subdirectory(AppRevenueCatQMLDemo)
