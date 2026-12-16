
cmake_minimum_required(VERSION 3.20)

project(DllPractice)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# =========================
# TASK 1 - MathLib
# =========================

add_library(MathLib SHARED
        task1/MathLib.cpp
)

target_compile_definitions(MathLib PRIVATE MATHLIB_EXPORTS)

add_executable(DllPractice
        main.cpp
)

target_link_libraries(DllPractice PRIVATE MathLib)


# =========================
# TASK 2 - Arithmetic
# =========================

add_library(MathLib2 SHARED
        task2/MathLib2.cpp
)

target_compile_definitions(MathLib2 PRIVATE MATHLIB2_EXPORTS)

add_executable(Task2
        task2/main2.cpp
)

target_link_libraries(Task2 PRIVATE MathLib2)


# =========================
# TASK 3 - ArrayLib
# =========================

add_library(ArrayLib SHARED
        task3/ArrayLib.cpp
)

target_compile_definitions(ArrayLib PRIVATE ARRAYLIB_EXPORTS)

add_executable(Task3
        task3/main3.cpp
)

target_link_libraries(Task3 PRIVATE ArrayLib)


# =========================
# TASK 4 - Geometry DLL
# =========================

add_library(Geometry SHARED
        task4/Geometry.cpp
)

target_compile_definitions(Geometry PRIVATE GEOMETRY_EXPORTS)

set_target_properties(Geometry PROPERTIES
        PREFIX ""
        OUTPUT_NAME "Geometry"
)

add_executable(Task4
        task4/main4.cpp
)

add_dependencies(Task4 Geometry)

add_custom_command(TARGET Task4 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:Geometry>
        $<TARGET_FILE_DIR:Task4>
)


# =========================
# TASK 5 - Statistics DLL
# =========================

add_library(Statistics SHARED
        task5/Statistics.cpp
)

target_compile_definitions(Statistics PRIVATE STATISTICS_EXPORTS)

set_target_properties(Statistics PROPERTIES
        PREFIX ""
        OUTPUT_NAME "Statistics"
)

add_executable(Task5
        task5/main5.cpp
)

add_dependencies(Task5 Statistics)

add_custom_command(TARGET Task5 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:Statistics>
        $<TARGET_FILE_DIR:Task5>
)
