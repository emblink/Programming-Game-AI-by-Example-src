# Add Common as a library
add_library(Common STATIC)
file(GLOB_RECURSE COMMON_SRC
    2D/*.cpp
    Debug/*.cpp
    fuzzy/*.cpp
    Game/*.cpp
    Messaging/*.cpp
    misc/*.cpp
    Time/*.cpp
)
target_sources(Common PRIVATE ${COMMON_SRC})

# add_subdirectory(lua-5.0/src)
add_subdirectory(lua-5.4.8/src)