include_guard(GLOBAL)
include(FetchContent)
FetchContent_Declare(wasm3
    GIT_REPOSITORY https://github.com/wasm3/wasm3.git
    GIT_TAG 28ecb9af6d2040e474a70f7cb7f43666740141fb
    SOURCE_SUBDIR no-cmake-project)
FetchContent_MakeAvailable(wasm3)

file(GLOB PERLIN_API_WASM3_SOURCES CONFIGURE_DEPENDS "${wasm3_SOURCE_DIR}/source/*.c")
list(FILTER PERLIN_API_WASM3_SOURCES EXCLUDE REGEX "m3_api_")
add_library(perlin_api_wasm3 STATIC ${PERLIN_API_WASM3_SOURCES})
target_include_directories(perlin_api_wasm3 PUBLIC "${wasm3_SOURCE_DIR}/source")
target_compile_definitions(perlin_api_wasm3 PRIVATE d_m3HasTracer=0)
add_library(perlin_api_host STATIC ${PERLIN_API_HOST_CORE_SOURCES} ${PERLIN_API_HOST_WASM3_SOURCES})
target_link_libraries(perlin_api_host PUBLIC perlin::api perlin_api_wasm3)
