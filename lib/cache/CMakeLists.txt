# Cache Library

# Source files for the library
set(CACHE_SOURCES
    source/LRUCache.cpp
)

# Header files directory
set(CACHE_HEADERS
    include
)

# Create the library
add_library(cache STATIC ${CACHE_SOURCES})

# Add include directories
target_include_directories(cache 
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Enable position independent code (useful for shared libraries)
set_target_properties(cache PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)
