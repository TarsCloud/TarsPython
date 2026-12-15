
if(APPLE)
     set(CMAKE_SHARED_LINKER_FLAGS "-undefined dynamic_lookup")
endif()

FILE(GLOB_RECURSE SRC_PYBIND "./pybind11/*.cpp")
# FILE(GLOB_RECURSE SRC_PYBIND "./test/*.cpp")

add_library(${LIB_NET_CORE} SHARED ${SRC_PYBIND} )

if(WIN32)
target_compile_options(${LIB_NET_CORE} PRIVATE /MT)
endif()

target_include_directories(${LIB_NET_CORE} PRIVATE ${Python3_INCLUDE_DIRS})

if(NOT WIN32)
set_target_properties(${LIB_NET_CORE} PROPERTIES PREFIX "" SUFFIX ".so")
endif()

if(NOT APPLE)
# mac下导致程序直接crash
target_link_libraries(${LIB_NET_CORE} PRIVATE ${Python3_LIBRARIES} )
endif()

if(APPLE)
    target_link_libraries(${LIB_NET_CORE} PRIVATE tarsservant tarsutil pthread dl)
elseif(WIN32)
    target_link_libraries(${LIB_NET_CORE} PRIVATE tarsservant tarsutil)
elseif(UNIX) 
    target_link_libraries(${LIB_NET_CORE} PRIVATE -Wl,--whole-archive tarsservant tarsutil ${LIB_MYSQL} pthread dl rt -Wl,--no-whole-archive)
endif()

add_dependencies(${LIB_NET_CORE} thirdparty)

set(TARGET_DLL_DIR "${PYTHON_BUILD_DIR}/tars")

set_target_properties(${LIB_NET_CORE} PROPERTIES
        MODULE_OUTPUT_DIRECTORY "${TARGET_DLL_DIR}"
        MODULE_OUTPUT_DIRECTORY_DEBUG "${TARGET_DLL_DIR}"
        MODULE_OUTPUT_DIRECTORY_RELEASE "${TARGET_DLL_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${TARGET_DLL_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${TARGET_DLL_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${TARGET_DLL_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${TARGET_DLL_DIR}"
        RUNTIME_OUTPUT_DIRECTORY "${TARGET_DLL_DIR}"
        LIBRARY_OUTPUT_DIRECTORY_DEBUG "${TARGET_DLL_DIR}"
        LIBRARY_OUTPUT_DIRECTORY_RELEASE "${TARGET_DLL_DIR}"
        LIBRARY_OUTPUT_DIRECTORY "${TARGET_DLL_DIR}"
        )

add_dependencies(${LIB_NET_CORE} ${COPY_CODE})

set(COPY_DLL copy_dll)
add_custom_target(${COPY_DLL} ALL
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:${LIB_NET_CORE}> "${CMAKE_SOURCE_DIR}/lib/python/tars/"
        )
add_dependencies(${COPY_DLL} ${LIB_NET_CORE})
