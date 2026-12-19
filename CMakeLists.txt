cmake_minimum_required(VERSION 3.16)
project(EMULATOR VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)

if(MSVC)
    add_compile_options(/Ox /GF)
    add_compile_options(/MT)
endif()

find_package(Qt6 REQUIRED COMPONENTS
    Quick QuickPrivate
    Gui GuiPrivate
    Core CorePrivate
)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appEMULATOR
    main.cpp
    functions.hpp

)

# qt_add_qml_module(appEMULATOR
#     URI "EMULATOR"
#     VERSION 1.0
#     QML_FILES
#     SOURCES
#     functions.hpp
#     DEPENDENCIES
#     QtQuick QtQuickPrivate
#     Gui GuiPrivate
#     Core CorePrivate
#     NO_GENERATE_AOT_VALIDATION
#     ENABLE_TYPE_COMPILER
# )

set_target_properties(appEMULATOR PROPERTIES
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appEMULATOR
    PRIVATE
    Qt6::Quick
    Qt6::QuickPrivate
    Qt6::Gui Qt6::GuiPrivate
    Qt6::Core Qt6::CorePrivate
)

if(WIN32)
    set(INSTALL_BINDIR ".")
else()
    set(INSTALL_BINDIR "bin")
endif()

install(TARGETS appEMULATOR
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
