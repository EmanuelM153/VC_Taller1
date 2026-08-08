cmake_minimum_required(VERSION 4.3)
project(Taller1)

find_package(OpenCV REQUIRED)

add_executable(testOpenCV)
add_executable(visor_cli)
add_executable(testOpenCV2)

target_sources(testOpenCV
    PRIVATE
    test_OpenCV.cpp
)

target_sources(visor_cli
    PRIVATE
    visor_cli.cpp
)

target_sources(testOpenCV2
    PRIVATE
    test_OpenCV2.cpp
)

target_include_directories(testOpenCV PRIVATE
${OpenCV_INCLUDE_DIRS})
target_include_directories(visor_cli PRIVATE
${OpenCV_INCLUDE_DIRS})
target_include_directories(testOpenCV2 PRIVATE
${OpenCV_INCLUDE_DIRS})

target_link_libraries(testOpenCV PRIVATE ${OpenCV_LIBS})
target_link_libraries(visor_cli PRIVATE ${OpenCV_LIBS})
target_link_libraries(testOpenCV2 PRIVATE ${OpenCV_LIBS})
