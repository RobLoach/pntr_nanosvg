set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${CMAKE_CURRENT_SOURCE_DIR}/../cmake)

find_package(pntr REQUIRED)
find_package(nanosvg REQUIRED)

add_executable(pntr_nanosvg_test pntr_nanosvg_test.c)
target_link_libraries(pntr_nanosvg_test PUBLIC
    pntr
    pntr_nanosvg
)

# pntr_nanosvg compiles nanosvg itself, so only the headers are needed
target_include_directories(pntr_nanosvg_test PRIVATE ${nanosvg_SOURCE_DIR}/src)
set_property(TARGET pntr_nanosvg_test PROPERTY C_STANDARD 11)

list(APPEND CMAKE_CTEST_ARGUMENTS "--output-on-failure")
add_test(NAME pntr_nanosvg_test COMMAND pntr_nanosvg_test)

# nanosvg compiled separately, with pntr_nanosvg opted out of compiling it
add_executable(pntr_nanosvg_no_impl_test pntr_nanosvg_no_impl_test.c nanosvg_impl.c)
target_link_libraries(pntr_nanosvg_no_impl_test PUBLIC
    pntr
    pntr_nanosvg
)
target_include_directories(pntr_nanosvg_no_impl_test PRIVATE ${nanosvg_SOURCE_DIR}/src)
set_property(TARGET pntr_nanosvg_no_impl_test PROPERTY C_STANDARD 11)
add_test(NAME pntr_nanosvg_no_impl_test COMMAND pntr_nanosvg_no_impl_test)

# C++
enable_language(CXX)
add_executable(pntr_nanosvg_cpp_test pntr_nanosvg_cpp_test.cpp)
target_link_libraries(pntr_nanosvg_cpp_test PUBLIC
    pntr
    pntr_nanosvg
)
target_include_directories(pntr_nanosvg_cpp_test PRIVATE ${nanosvg_SOURCE_DIR}/src)
add_test(NAME pntr_nanosvg_cpp_test COMMAND pntr_nanosvg_cpp_test)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/resources DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
