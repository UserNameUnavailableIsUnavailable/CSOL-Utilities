include("${CMAKE_SOURCE_DIR}/cmake/lua.cmake")

add_library(
    lghubex_app_impl
    STATIC
    app/pch.cpp
    app/injector.cpp
)

add_library(
    lghubex_dll_impl
    STATIC
    dll/pattern.c
    dll/hook.c
    dll/features.c
    dll/storage.cpp
)

add_executable(
    lghubex_app
    app/app.cpp
)

# add the .rc file for non-Debug configurations
target_sources(lghubex_app PRIVATE
    $<$<NOT:$<CONFIG:Debug>>:lghubex.rc>
)

# disable the automatic manifest for non-Debug configurations
target_link_options(lghubex_app PRIVATE
    $<$<NOT:$<CONFIG:Debug>>:/MANIFEST:NO>
)

target_link_libraries(
    lghubex_app
    PRIVATE
    lghubex_app_impl
)

add_library(
    lghubex_dll
    SHARED
    dll/dll.c
)

target_link_libraries(
    lghubex_dll
    PRIVATE
    lghubex_dll_impl
)

find_package(CLI11 CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(minhook CONFIG REQUIRED)
find_package(Lua CONFIG REQUIRED)

target_precompile_headers(
    lghubex_app_impl
    PRIVATE
    app/pch.hpp
)

target_precompile_headers(
    lghubex_app
    REUSE_FROM
    lghubex_app_impl
)

target_link_libraries(
    lghubex_app_impl
    PUBLIC
    spdlog::spdlog
    UtilitiesLib
    CLI11::CLI11
)

target_link_libraries(
    lghubex_dll_impl
    PUBLIC
    minhook::minhook
    UtilitiesLib
    Lua::Static
)

target_compile_definitions(
    lghubex_dll_impl
    PRIVATE
    $<$<CONFIG:Debug>:PROJECT_ROOT="${PROJECT_SOURCE_DIR}">
)

set_target_properties(lghubex_app PROPERTIES OUTPUT_NAME "lghubex")
set_target_properties(lghubex_dll PROPERTIES OUTPUT_NAME "lghubex")
