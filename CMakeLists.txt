cmake_minimum_required(VERSION 3.16)

project(MuhendisHesapMakinesi VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

set(APP_SOURCES
    src/main.cpp
    src/Localization.h
    src/Units.h
    src/Units.cpp
    src/XpTheme.h
    src/XpTheme.cpp
    src/XpIcons.h
    src/XpIcons.cpp
    src/CalculatorTypes.h
    src/CalculatorRegistry.h
    src/CalculatorRegistry.cpp
    src/calculators/ElectricalCalculators.h
    src/calculators/ElectricalCalculators.cpp
    src/calculators/MechanicalCalculators.h
    src/calculators/MechanicalCalculators.cpp
    src/calculators/ChemicalCalculators.h
    src/calculators/ChemicalCalculators.cpp
    src/CalculatorPage.h
    src/CalculatorPage.cpp
    src/MainWindow.h
    src/MainWindow.cpp
)

if(WIN32 AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/resources/app.rc")
    list(APPEND APP_SOURCES resources/app.rc)
endif()

qt_add_executable(MuhendisHesapMakinesi ${APP_SOURCES})

target_include_directories(MuhendisHesapMakinesi PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(MuhendisHesapMakinesi PRIVATE
    Qt6::Widgets
)

set_target_properties(MuhendisHesapMakinesi PROPERTIES
    WIN32_EXECUTABLE ON
)
