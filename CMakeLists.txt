cmake_minimum_required(VERSION 3.21)

project(TarsPython)

include("${CMAKE_CURRENT_LIST_DIR}/tarscpp/cmake/CheckTarsc.cmake")

option(TARS_MYSQL "default mysql" ON)

if(WIN32)
    option(TARS_INSTALL_PATH "tars install path" "c:\\tars\\cpp")
    include (${TARS_INSTALL_PATH}\\makefile\\tars-tools.cmake)
else()
    option(TARS_INSTALL_PATH "tars install path" "/usr/local/tars/cpp")
    include (${TARS_INSTALL_PATH}/makefile/tars-tools.cmake)
endif()

#生成版本信息
set(VERSION_MAJOR 1) # 主版本号
set(VERSION_MINOR 0) # 次版本号
set(VERSION_PATCH 0) # patch号

string(TIMESTAMP VERSION_TIMESTAMP "%Y%m%d%H%M%S") # 获取生成时间
set(SDK_VERSION "${VERSION_MAJOR}.${VERSION_MINOR}.${VERSION_PATCH}") # event 版本号

# IF (WIN32)
#     option(MT_MODE "default compile as md" on)
#     set(MT_MODE ON)
#     if (MT_MODE)
#         message("change to mt mode...")
#         set(CMAKE_USER_MAKE_RULES_OVERRIDE "${CMAKE_SOURCE_DIR}/cmake/modules/ChangToMT.cmake")
#     endif (MT_MODE)
# endif ()

add_definitions(-DTARS_STD_SHARED_PTR)
# message("CMAKE_BUILD_TYPE:${CMAKE_BUILD_TYPE}")

#平台
IF (WIN32)
    #    MESSAGE(STATUS "This is windows.")
    set(PLATFORM "win")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /wd4101 /wd4244 /wd4996 /wd4091 /wd4503  ")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /wd4101 /wd4244 /wd4996 /wd4091 /wd4503 /wd4267 /wd4800 /wd4251 /wd4217 /wd4100 /wd4311 /wd4302")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /bigobj  /ZI")
    
    # set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /MTd")
    # set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /MT")
    
    add_compile_options("$<$<C_COMPILER_ID:MSVC>:/utf-8>")
    add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")
    # set(CMAKE_CXX_STANDARD 11)

ELSEIF (UNIX)
    if (APPLE)
        # set(CMAKE_CXX_STANDARD 17)
        #  MESSAGE(STATUS "This is MacOS64.")
        set(PLATFORM "mac")
    else ()
        # set(CMAKE_CXX_STANDARD 11)
        #        MESSAGE(STATUS "This is Linux64.")
        set(PLATFORM "linux")
        add_link_options(-rdynamic)
        add_definitions(-Wno-return-type-c-linkage)
    endif ()
    
    set(LIBPATH ${PLATFORM})
    #    SET(CMAKE_SHARED_LIBRARY_LINK_CXX_FLAGS "")
    ADD_DEFINITIONS(-Wno-deprecated -fexceptions)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -O2 -fPIC ")
    add_definitions(-fPIC)
    
    #set(CMAKE_CXX_FLAGS_DEBUG "$ENV{CXXFLAGS} -Wall -fno-builtin-malloc -fno-builtin-calloc -fno-builtin-realloc -fno-builtin-free")
    set(CMAKE_CXX_FLAGS_DEBUG "$ENV{CXXFLAGS} -Wall -g")
    set(CMAKE_CXX_FLAGS_RELEASE "$ENV{CXXFLAGS} -O2 -Wall  -fno-strict-aliasing -fno-omit-frame-pointer")
    # set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}  -Wno-builtin-macro-redefined -D__FILE__='\"$(notdir $(abspath $<))\"'")
    # set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS}  -Wno-builtin-macro-redefined -D__FILE__='\"$(notdir $(abspath $<))\"'")

ELSE ()
    MESSAGE(STATUS "================ ERROR: This platform is unsupported!!! ================")
ENDIF (WIN32)

# option(CI_MODE "default compile as md" on)

# include_directories(${CMAKE_SOURCE_DIR})

# list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake/modules/")
#list(APPEND CMAKE_PREFIX_PATH "C:/ProgramData/Miniconda3/Lib/site-packages/pybind11/share/cmake/pybind11")

#message("CMAKE_MODULE_PATH: ${CMAKE_MODULE_PATH}")

#set(PYTHON_EXECUTABLE "/root/anaconda3/envs/py3.7/bin/python")

#set(Python3_FIND_FRAMEWORK "")
set(Python3_FIND_VIRTUALENV "ONLY")
# python
find_package(Python3 COMPONENTS Interpreter Development REQUIRED)

set(PYTHON_MAJOR_VERSION ${Python3_VERSION_MAJOR})
set(PYTHON_MINOR_VERSION ${Python3_VERSION_MINOR})
set(PYTHON_COMMAND ${Python3_EXECUTABLE})

macro(os OS_TYPE)
    set(OS_TYPE "${CMAKE_SYSTEM_NAME}")

    if (${CMAKE_SYSTEM_NAME} STREQUAL "Windows")
        set(OS_TYPE "windows")
    elseif(${CMAKE_SYSTEM_NAME} STREQUAL "Darwin")
        set(OS_TYPE "macosx")
    elseif(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
        set(OS_TYPE "linux")
    endif()

endmacro ()

os(OS_TYPE)
set(CPU_TYPE ${CMAKE_SYSTEM_PROCESSOR})

find_program(SW_VERSION_TOOL sw_vers)

set(PYTHON_PLATFORM "${OS_TYPE}_${CPU_TYPE}")
#set(PYTHON_PLATFORM "${Python3_SOABI}")

if(APPLE)
    # Match the interpreter used to build the native extension.
    execute_process(COMMAND "${Python3_EXECUTABLE}" -c
        "import sysconfig; print(sysconfig.get_platform().replace('-', '_').replace('.', '_'))"
        OUTPUT_VARIABLE PYTHON_PLATFORM OUTPUT_STRIP_TRAILING_WHITESPACE
        COMMAND_ERROR_IS_FATAL ANY)
endif ()


message("Python3_VERSION_MAJOR     ${Python3_VERSION_MAJOR}")
message("Python3_VERSION_MINOR     ${Python3_VERSION_MINOR}")
message("Python3_EXECUTABLE        ${Python3_EXECUTABLE}")
message("Python3_LIBRARIES         ${Python3_LIBRARIES}")
message("Python3_INCLUDE_DIRS      ${Python3_INCLUDE_DIRS}")
message("Python3_INTERPRETER_ID    ${Python3_INTERPRETER_ID}")
message("Python3_SOABI             ${Python3_SOABI}")
message("CPU_TYPE:                 ${CPU_TYPE}")
message("OS_TYPE:                  ${OS_TYPE}")
message("Python3_SOABI:            ${Python3_SOABI}")
message("PYTHON_PLATFORM:          ${PYTHON_PLATFORM}")

include(ExternalProject)
add_custom_target(thirdparty)

include(pybind11.cmake)

include_directories(${CMAKE_BINARY_DIR}/src/pybind11/include)

set(LIB_NET_CORE "kernel.${Python3_SOABI}")
set(TOOL_TARS_PY "tars2py")

add_definitions(-DPYBIND11_NO_ASSERT_GIL_HELD_INCREF_DECREF)
# Configure the generator before the wheel target consumes its path.
add_subdirectory(src)
add_subdirectory(lib)

add_custom_target(compiler
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMAND docker build --progress=plain . -t tars-python-compiler -f compiler/Dockerfile --build-arg COPY_SOURCES_LIST=true
        COMMENT "make tars python compiler")

