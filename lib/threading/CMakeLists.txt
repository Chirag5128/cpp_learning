# ThreadPoolManager Library

# Source files for the library
set(THREADING_SOURCES
    source/ThreadPoolManager.cpp
)

# Header files directory
set(THREADING_HEADERS
    include
)

# Create the library
add_library(threading STATIC ${THREADING_SOURCES})

# Add include directories
target_include_directories(threading 
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Enable position independent code (useful for shared libraries)
set_target_properties(threading PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)
