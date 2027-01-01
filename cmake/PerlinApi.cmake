include_guard(GLOBAL)

get_filename_component(PERLIN_API_DIR "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(PERLIN_API_SCHEMA_DIR "${PERLIN_API_DIR}/api")
set(PERLIN_API_SDK_DIR "${PERLIN_API_DIR}/sdk")
set(PERLIN_API_INCLUDE_DIRS "${PERLIN_API_DIR}/sdk" "${PERLIN_API_DIR}")
set(PERLIN_API_HOST_CORE_SOURCES "${PERLIN_API_DIR}/host/PluginCore.cpp")
set(PERLIN_API_HOST_WASMEDGE_SOURCES "${PERLIN_API_DIR}/host/WasmRuntime.cpp")
set(PERLIN_API_HOST_WASMEDGE_STOP_SOURCES "${PERLIN_API_DIR}/host/WasmEdgeStop.cpp")
set(PERLIN_API_HOST_WASM3_SOURCES "${PERLIN_API_DIR}/host/WasmRuntimeWasm3.cpp")

file(GLOB_RECURSE PERLIN_API_SCHEMA_FILES CONFIGURE_DEPENDS "${PERLIN_API_SCHEMA_DIR}/*.papi")
file(GLOB_RECURSE PERLIN_API_CODEGEN_FILES CONFIGURE_DEPENDS "${PERLIN_API_DIR}/codegen/*.py")

if(NOT TARGET perlin_api)
    add_library(perlin_api INTERFACE)
    target_include_directories(perlin_api INTERFACE ${PERLIN_API_INCLUDE_DIRS})
    target_compile_features(perlin_api INTERFACE cxx_std_23)
    add_library(perlin::api ALIAS perlin_api)
endif()

# Consumers check the headers during configuration, before build targets run.
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    ${PERLIN_API_SCHEMA_FILES} ${PERLIN_API_CODEGEN_FILES})
find_package(Python3 QUIET COMPONENTS Interpreter)
if(Python3_FOUND)
    execute_process(COMMAND "${Python3_EXECUTABLE}" "${PERLIN_API_DIR}/codegen/generate.py" --ensure
        COMMAND_ERROR_IS_FATAL ANY)
elseif(NOT EXISTS "${PERLIN_API_SDK_DIR}/perlin/gen/abi_spec.hpp")
    message(FATAL_ERROR "A source checkout needs Python 3 to generate the SDK. The SDK artifact includes the headers.")
endif()
if(Python3_FOUND AND NOT TARGET perlin_api_codegen)
    add_custom_target(perlin_api_codegen
        COMMAND ${Python3_EXECUTABLE} "${PERLIN_API_DIR}/codegen/generate.py"
        WORKING_DIRECTORY "${PERLIN_API_DIR}"
        SOURCES ${PERLIN_API_SCHEMA_FILES}
        COMMENT "Regenerating the Perlin mod ABI from api"
        VERBATIM)
endif()

function(perlin_api_add_checks)
    cmake_parse_arguments(PARSE_ARGV 0 CHK "" "CLIENT;SERVER" "")
    if(Python3_FOUND)
        set(host_args "")
        if(CHK_CLIENT)
            list(APPEND host_args --client "${CHK_CLIENT}")
        endif()
        if(CHK_SERVER)
            list(APPEND host_args --server "${CHK_SERVER}")
        endif()
        add_test(NAME perlin_api_codegen_check
            COMMAND ${Python3_EXECUTABLE} "${PERLIN_API_DIR}/codegen/generate.py" --check)
        add_test(NAME perlin_api_compat_check
            COMMAND ${Python3_EXECUTABLE} "${PERLIN_API_DIR}/tools/check_compat.py")
        add_test(NAME perlin_api_host_check
            COMMAND ${Python3_EXECUTABLE} "${PERLIN_API_DIR}/tools/check_api.py" ${host_args})
    endif()
endfunction()

include("${CMAKE_CURRENT_LIST_DIR}/PerlinPlugin.cmake")
