cmake_minimum_required(VERSION 3.16)

project(KatalogKaryaMinimalis VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(KatalogKaryaMinimalis
    main.cpp

    datamodel.h
    datamanager.h
    datamanager.cpp

    mainwindow.h
    mainwindow.cpp
    mainwindow.ui

    tambahkaryadialog.h
    tambahkaryadialog.cpp
    tambahkaryadialog.ui

    detailkaryawindow.h
    detailkaryawindow.cpp
    detailkaryawindow.ui

    kelompokwindow.h
    kelompokwindow.cpp
    kelompokwindow.ui
)

target_link_libraries(KatalogKaryaMinimalis PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

set_target_properties(KatalogKaryaMinimalis PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/data")
foreach(csv_file katalog_karya.csv daftar_ulasan.csv daftar_kelompok.csv)
    if(NOT EXISTS "${CMAKE_CURRENT_BINARY_DIR}/data/${csv_file}")
        configure_file(
            "${CMAKE_CURRENT_SOURCE_DIR}/data/${csv_file}"
            "${CMAKE_CURRENT_BINARY_DIR}/data/${csv_file}"
            COPYONLY
        )
    endif()
endforeach()

include(GNUInstallDirs)
install(TARGETS KatalogKaryaMinimalis
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
