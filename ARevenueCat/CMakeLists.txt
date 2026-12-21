cmake_minimum_required(VERSION 3.16)


## ----------------------------------------
## Global settings

set(A_NAME_TARGET ARevenueCat)
set(A_PREFIX A_${A_NAME_TARGET})


## ----------------------------------------
## Project settings

project(${A_NAME_TARGET} LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(A_OPTION_USING_PCH "${A_NAME_TARGET} using PCH support" ON)


## ----------------------------------------
## Library variables

set(${A_PREFIX}_DIR_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(${A_PREFIX}_DIR_PLATFORMS ${${A_PREFIX}_DIR_ROOT}/Platforms)

set(${A_PREFIX}_SOURCES)
set(${A_PREFIX}_SOURCES_PRECOMPILED_HEADERS_PUBLIC)
set(${A_PREFIX}_SOURCES_PRECOMPILED_HEADERS_PRIVATE)
set(${A_PREFIX}_SOURCES_HEADERS)
set(${A_PREFIX}_SOURCES_CPP)
set(${A_PREFIX}_SOURCES_RESOURCES)

set(${A_PREFIX}_INCLUDE_DIR_PUBLIC)
set(${A_PREFIX}_INCLUDE_DIR_PRIVATE)


## ----------------------------------------
## Library sources

set(${A_PREFIX}_SOURCES_PRECOMPILED_HEADERS_PUBLIC
	${${A_PREFIX}_SOURCES_PRECOMPILED_HEADERS_PUBLIC}
	arevenuecat_pch.h
)

set(${A_PREFIX}_SOURCES_HEADERS
	${${A_PREFIX}_SOURCES_HEADERS}
	arevenuecat.h
	arevenuecatconfig.h
	Driver/arcdriver.h
)

set(${A_PREFIX}_SOURCES_CPP
	${${A_PREFIX}_SOURCES_CPP}
	arevenuecat.cpp
	Driver/arcdriver.cpp
)

set(${A_PREFIX}_SOURCES
	${${A_PREFIX}_SOURCES}
	${${A_PREFIX}_SOURCES_PRECOMPILED_HEADERS_PRIVATE}
	${${A_PREFIX}_SOURCES_PRECOMPILED_HEADERS_PUBLIC}
	${${A_PREFIX}_SOURCES_HEADERS}
	${${A_PREFIX}_SOURCES_CPP}
	${${A_PREFIX}_SOURCES_RESOURCES}
)

set(${A_PREFIX}_INCLUDE_DIR_PUBLIC
	${${A_PREFIX}_INCLUDE_DIR_PUBLIC}
	${${A_PREFIX}_DIR_ROOT}
	${${A_PREFIX}_DIR_ROOT}/Driver
	${${A_PREFIX}_DIR_ROOT}/Driver/MacOS
	${${A_PREFIX}_DIR_ROOT}/Driver/IOS
	${${A_PREFIX}_DIR_ROOT}/Driver/Android
)

if(APPLE AND NOT IOS)

	set(${A_PREFIX}_MACOS_SOURCES_HEADERS
		Driver/MacOS/arcdrivermacos.h
	)

	set(${A_PREFIX}_MACOS_SOURCES_CPP
		Driver/MacOS/arcdrivermacos.cpp
	)

	set(${A_PREFIX}_SOURCES
		${${A_PREFIX}_SOURCES}
		${${A_PREFIX}_MACOS_SOURCES_HEADERS}
		${${A_PREFIX}_MACOS_SOURCES_CPP}
	)

endif()

if(IOS)

	set(${A_PREFIX}_IOS_SOURCES_HEADERS
		Driver/IOS/arcdriverios.h
		Driver/IOS/arcdriveriosnative.h
	)

	set(${A_PREFIX}_IOS_SOURCES_CPP
		Driver/IOS/arcdriverios.cpp
	)

	set(${A_PREFIX}_IOS_SOURCES_SWIFT
		Driver/IOS/arcdriveriosnative.swift
	)

	set(${A_PREFIX}_SOURCES
		${${A_PREFIX}_SOURCES}
		${${A_PREFIX}_IOS_SOURCES_HEADERS}
		${${A_PREFIX}_IOS_SOURCES_CPP}
	)

endif()

if(ANDROID)

	set(${A_PREFIX}_ANDROID_SOURCES_HEADERS
		Driver/Android/arcdriverandroid.h
	)

	set(${A_PREFIX}_ANDROID_SOURCES_CPP
		Driver/Android/arcdriverandroid.cpp
	)

	set(${A_PREFIX}_ANDROID_DIR ${${A_PREFIX}_DIR_ROOT}/Driver/Android)

	set(${A_PREFIX}_ANDROID_SOURCES_JAVA
		Driver/Android/src/systems/arboreus/ARevenueNative/ARevenueBridge.java
	)

	set(${A_PREFIX}_ANDROID_MANIFEST ${${A_PREFIX}_ANDROID_DIR}/AndroidManifest.xml)
	set(${A_PREFIX}_ANDROID_PROGUARD ${${A_PREFIX}_ANDROID_DIR}/proguard-arevenuecat.pro)
	set(${A_PREFIX}_ANDROID_GRADLE ${${A_PREFIX}_ANDROID_DIR}/arevenuecat.gradle.in)
	set(${A_PREFIX}_ANDROID_SETTINGS ${${A_PREFIX}_ANDROID_DIR}/libs/RevenueCat.cmake)

	set(${A_PREFIX}_ANDROID_SOURCES_OTHER
		${${A_PREFIX}_ANDROID_MANIFEST}
		${${A_PREFIX}_ANDROID_PROGUARD}
		${${A_PREFIX}_ANDROID_GRADLE}
	)

	set(${A_PREFIX}_SOURCES
		${${A_PREFIX}_SOURCES}
		${${A_PREFIX}_ANDROID_SOURCES_HEADERS}
		${${A_PREFIX}_ANDROID_SOURCES_CPP}
		${${A_PREFIX}_ANDROID_SOURCES_JAVA}
		${${A_PREFIX}_ANDROID_SOURCES_OTHER}
	)

endif()


## ----------------------------------------
## Qt settings

find_package(Qt6 REQUIRED COMPONENTS Core)

qt_standard_project_setup(REQUIRES 6.8)
qt_add_library(${A_NAME_TARGET} STATIC ${${A_PREFIX}_SOURCES})

target_link_libraries(${A_NAME_TARGET}
	PUBLIC
		Qt6::Core
		ACMake
		ALogger
)

target_compile_definitions(${A_NAME_TARGET}
	PRIVATE
		AREVENUECAT_LIBRARY
)

target_include_directories(${A_NAME_TARGET}
	PUBLIC ${${A_PREFIX}_INCLUDE_DIR_PUBLIC}
	PRIVATE ${${A_PREFIX}_INCLUDE_DIR_PRIVATE}
)


## ----------------------------------------
## RevenueCat iOS framework settings

if(IOS)

	if(NOT DEFINED A_CONF_IOS_PATH_REVENUECAT_FRAMEWORK)
		message(FATAL_ERROR "A_CONF_IOS_PATH_REVENUECAT_FRAMEWORK is not defined")
	endif()

	set(${A_PREFIX}_PATH_REVENUECAT_FRAMEWORK "${A_CONF_IOS_PATH_REVENUECAT_FRAMEWORK}")

	if(CMAKE_OSX_SYSROOT MATCHES "iphonesimulator")
		set(${A_PREFIX}_DIR_CURRENT_REVENUECAT "${${A_PREFIX}_PATH_REVENUECAT_FRAMEWORK}/Simulator")
		set(${A_PREFIX}_PATH_CHOSEN_REVENUECAT "${${A_PREFIX}_PATH_REVENUECAT_FRAMEWORK}/Simulator/RevenueCat.framework")
	else()
		set(${A_PREFIX}_DIR_CURRENT_REVENUECAT "${${A_PREFIX}_PATH_REVENUECAT_FRAMEWORK}/Device")
		set(${A_PREFIX}_PATH_CHOSEN_REVENUECAT "${${A_PREFIX}_PATH_REVENUECAT_FRAMEWORK}/Device/RevenueCat.framework")
	endif()
	if(NOT EXISTS "${${A_PREFIX}_PATH_CHOSEN_REVENUECAT}")
		message(FATAL_ERROR "No RevenueCat framework: ${${A_PREFIX}_PATH_CHOSEN_REVENUECAT}")
	endif()

	target_compile_options(${A_NAME_TARGET}
		PRIVATE
			"-F${${A_PREFIX}_DIR_CURRENT_REVENUECAT}"
	)

	set_target_properties(${A_NAME_TARGET}
		PROPERTIES
			XCODE_ATTRIBUTE_FRAMEWORK_SEARCH_PATHS "${${A_PREFIX}_DIR_CURRENT_REVENUECAT}"
			A_REVENUECAT_FRAMEWORK_DIR "${${A_PREFIX}_DIR_CURRENT_REVENUECAT}"
			A_REVENUECAT_FRAMEWORK_PATH "${${A_PREFIX}_PATH_CHOSEN_REVENUECAT}"
	)

	target_link_libraries(${A_NAME_TARGET}
		PUBLIC
			"${${A_PREFIX}_PATH_CHOSEN_REVENUECAT}"
			"-framework StoreKit"
			"-framework SystemConfiguration"
			"-framework Security"
			"-framework Foundation"
			"-framework UIKit"
			"-framework CFNetwork"
	)

	fAddSwiftLibrary(
		TARGET ${A_NAME_TARGET}
		SOURCES ${${A_PREFIX}_IOS_SOURCES_SWIFT}
		FRAMEWORK_DIRS ${${A_PREFIX}_DIR_CURRENT_REVENUECAT}
	)

	message(STATUS "Configured RevenueCat.framework")

endif()


## ----------------------------------------
## RevenueCat Android package settings

if(ANDROID)

	if(NOT EXISTS "${${A_PREFIX}_ANDROID_SETTINGS}")
		message(FATAL_ERROR "No RevenueCat Android settings: ${${A_PREFIX}_ANDROID_SETTINGS}")
	endif()
	include("${${A_PREFIX}_ANDROID_SETTINGS}")

	if(NOT DEFINED A_REVENUECAT_ANDROID_VERSION OR NOT DEFINED A_REVENUECAT_ANDROID_DEPENDENCIES)
		message(FATAL_ERROR "RevenueCat Android settings incomplete: ${${A_PREFIX}_ANDROID_SETTINGS}")
	endif()

	set(${A_PREFIX}_ANDROID_GRADLE_DEPENDENCIES "")
	foreach(${A_PREFIX}_ANDROID_DEPENDENCY IN LISTS A_REVENUECAT_ANDROID_DEPENDENCIES)
		string(APPEND ${A_PREFIX}_ANDROID_GRADLE_DEPENDENCIES
			"\timplementation \"${${A_PREFIX}_ANDROID_DEPENDENCY}\"\n"
		)
	endforeach()

	set(${A_PREFIX}_ANDROID_GRADLE_GENERATED "${CMAKE_CURRENT_BINARY_DIR}/arevenuecat.gradle")
	configure_file("${${A_PREFIX}_ANDROID_GRADLE}" "${${A_PREFIX}_ANDROID_GRADLE_GENERATED}" @ONLY)

	message(STATUS "Configured RevenueCat Android SDK ${A_REVENUECAT_ANDROID_VERSION}")

	fAddAndroidLibrary(
		TARGET ${A_NAME_TARGET}
		JAVA_DIR ${${A_PREFIX}_ANDROID_DIR}/src
		LIBS_DIR ${${A_PREFIX}_ANDROID_DIR}/libs
		LIBS_FILES purchases-defaults-release.aar
		MANIFEST ${${A_PREFIX}_ANDROID_MANIFEST}
		PROGUARD ${${A_PREFIX}_ANDROID_PROGUARD}
		GRADLE ${${A_PREFIX}_ANDROID_GRADLE_GENERATED}
	)

endif()


## ----------------------------------------
## Precompiled headers settings

if(
	NOT ${${A_PREFIX}_SOURCES_PRECOMPILED_HEADERS_PRIVATE} EQUAL "" OR
	NOT ${${A_PREFIX}_SOURCES_PRECOMPILED_HEADERS_PUBLIC} EQUAL ""
)
	if(CMAKE_VERSION VERSION_GREATER_EQUAL 3.16 AND A_OPTION_USING_PCH)
		message(STATUS "Using PCH for ${A_NAME_TARGET}")
		target_precompile_headers(${A_NAME_TARGET}
			PRIVATE ${${A_PREFIX}_SOURCES_PRECOMPILED_HEADERS_PRIVATE}
			PUBLIC ${${A_PREFIX}_SOURCES_PRECOMPILED_HEADERS_PUBLIC}
		)
		set(CMAKE_PCH_INSTANTIATE_TEMPLATES ON)
	else()
		message(STATUS "No PCH for ${A_NAME_TARGET}")
	endif()
endif()
