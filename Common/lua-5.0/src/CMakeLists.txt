set(CMAKE_C_STANDARD 99)

file(GLOB LUA_CORE_SOURCES *.c)
file(GLOB LUALIB_SOURCES lib/*.c)

add_library(lua STATIC ${LUA_CORE_SOURCES}) 
target_include_directories(lua PUBLIC ../include)
target_compile_definitions(lua PRIVATE -DLUA_COMPAT_ALL) 
target_compile_options(lua PRIVATE $<$<OR:$<CXX_COMPILER_ID:MSVC>,$<C_COMPILER_ID:MSVC>>:/W3 /MDd>) 

add_library(lualib STATIC ${LUALIB_SOURCES})
target_include_directories(lualib PUBLIC ../include)
target_link_libraries(lualib PRIVATE lua)