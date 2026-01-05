cmake_minimum_required(VERSION 3.10)
project(IPCClient LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BOOST_ROOT "/usr")
set(BOOST_INCLUDEDIR "/usr/include")
set(BOOST_LIBRARYDIR "/usr/lib")

find_package(Boost REQUIRED)

if(Boost_FOUND)
    include_directories(${Boost_INCLUDE_DIRS})
    message(STATUS "Boost found: ${Boost_INCLUDE_DIRS}")
else()
    message(FATAL_ERROR "Boost not found!")
endif()

add_executable(IPCClient
    src/main.cpp
    src/SharedMemorySegment.cpp
    src/ReaderThread.cpp
    src/WriterThread.cpp
    src/IPCClient.cpp
)

target_link_libraries(IPCClient
    ${Boost_LIBRARIES}
    pthread
)

install(TARGETS IPCClient DESTINATION bin)

enable_testing()
add_subdirectory(test)
