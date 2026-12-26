cmake_minimum_required(VERSION 3.21)

# Has to be before project(), which chooses Debug for MSVC
if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type")
endif ()

project(Ants_Simulation)

set(CMAKE_CXX_STANDARD 14)

set(SDL2_INCLUDE_DIR ${PROJECT_SOURCE_DIR}/lib/SDL/include)
if (CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(SDL2_LIB_DIR ${PROJECT_SOURCE_DIR}/lib/SDL/lib/x64)
else ()
    set(SDL2_LIB_DIR ${PROJECT_SOURCE_DIR}/lib/SDL/lib/x86)
endif ()

include_directories(${SDL2_INCLUDE_DIR})
link_directories(${SDL2_LIB_DIR})

add_executable(Ants_Simulation WIN32
        main.cpp
        Settings.h
        app/Application.cpp app/Application.h
        app/StartMenu.cpp app/StartMenu.h
        app/SimulationClock.cpp app/SimulationClock.h
        simulation/Simulation.cpp simulation/Simulation.h
        map/Map.cpp map/Map.h
        map/Maze.cpp map/Maze.h
        map/MapCell.cpp map/MapCell.h
        objects/Ant.cpp objects/Ant.h
        visualization/Visualizer.cpp visualization/Visualizer.h
        visualization/AntTexture.cpp visualization/AntTexture.h
        visualization/Text.cpp visualization/Text.h)

# Ninja may miss header changes when MSVC messages are not in English, and stale object files crash the program.
# So any changed header rebuilds everything.
get_target_property(PROJECT_SOURCES ${PROJECT_NAME} SOURCES)
set(PROJECT_HEADERS ${PROJECT_SOURCES})
list(FILTER PROJECT_HEADERS INCLUDE REGEX "\\.h$")
list(TRANSFORM PROJECT_HEADERS PREPEND "${PROJECT_SOURCE_DIR}/")
list(FILTER PROJECT_SOURCES INCLUDE REGEX "\\.cpp$")
set_source_files_properties(${PROJECT_SOURCES} PROPERTIES OBJECT_DEPENDS "${PROJECT_HEADERS}")

target_link_libraries(${PROJECT_NAME} SDL2main SDL2)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SDL2_LIB_DIR}/SDL2.dll $<TARGET_FILE_DIR:${PROJECT_NAME}>)
