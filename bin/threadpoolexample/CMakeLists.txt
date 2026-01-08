# ThreadPoolExample Executable

# Source files for the executable
set(THREADPOOL_EXAMPLE_SOURCES
    source/main.cpp
)

# Create the executable
add_executable(threadpoolexample ${THREADPOOL_EXAMPLE_SOURCES})

# Link against the threading library
target_link_libraries(threadpoolexample
    PRIVATE
        threading
)

# Add include directories for accessing library headers
target_include_directories(threadpoolexample
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/source
)

# Link pthread library (required for std::thread)
find_package(Threads REQUIRED)
target_link_libraries(threadpoolexample PRIVATE Threads::Threads)
