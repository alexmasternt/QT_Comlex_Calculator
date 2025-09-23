cmake_minimum_required(VERSION 3.19)
project(ComplexCalculator LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(ComplexCalculator
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    complexnumber.h complexnumber.cpp
    expressionparser.h expressionparser.cpp

)

# Копируем QSS файлы в директорию сборки
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/dark-theme.qss
               ${CMAKE_CURRENT_BINARY_DIR}/dark-theme.qss COPYONLY)
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/light-theme.qss
               ${CMAKE_CURRENT_BINARY_DIR}/light-theme.qss COPYONLY)

target_link_libraries(ComplexCalculator
    PRIVATE
        Qt::Core
        Qt::Widgets
)

include(GNUInstallDirs)

install(TARGETS ComplexCalculator
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET ComplexCalculator
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
