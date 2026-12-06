cmake_minimum_required(VERSION 3.19)
project(ZlinTouristManager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTORCC ON)

include(GNUInstallDirs)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)
qt_standard_project_setup()

qt_add_executable(ZlinTouristManager
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    addpackage.h
    addpackage.cpp
    addpackage.ui
    registertourist.h
    registertourist.cpp
    registertourist.ui
    findpackage.h
    findpackage.cpp
    findpackage.ui
    findtourist.h
    findtourist.cpp
    findtourist.ui
    datastore.h
    datastore.cpp
    resources.qrc
    data/data.json
)

target_link_libraries(ZlinTouristManager PRIVATE Qt6::Core Qt6::Widgets)

add_custom_command(TARGET ZlinTouristManager POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:ZlinTouristManager>/data"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/data/data.json"
            "$<TARGET_FILE_DIR:ZlinTouristManager>/data/data.json"
)

install(TARGETS ZlinTouristManager
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(DIRECTORY data/ DESTINATION ${CMAKE_INSTALL_BINDIR}/data)

qt_generate_deploy_app_script(
    TARGET ZlinTouristManager
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
