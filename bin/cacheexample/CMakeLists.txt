# ThreadPoolExample Executable

# Source files for the executable
set(LRUCACHE_EXAMPLE_SOURCES
    source/main.cpp
)

# Create the executable
add_executable(lrucache_example ${LRUCACHE_EXAMPLE_SOURCES})

# Link against the local libraries
target_link_libraries(lrucache_example
    PRIVATE
        cache
        threading
)

# Add include directories for accessing library headers
target_include_directories(lrucache_example
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/source
)

# Link pthread library (required for std::thread)
find_package(Threads REQUIRED)
target_link_libraries(lrucache_example PRIVATE Threads::Threads)
