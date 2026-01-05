cmake_minimum_required(VERSION 3.10)
enable_testing()

add_executable(test_ipc
    test_ipc.cpp
)

target_link_libraries(test_ipc
    ${Boost_LIBRARIES}
    pthread
)

add_test(NAME IPCTest COMMAND test_ipc)
