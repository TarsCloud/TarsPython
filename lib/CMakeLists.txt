set(PYTHON_CODE_DIR "${CMAKE_SOURCE_DIR}/lib/python")
set(PYTHON_BUILD_DIR "${PROJECT_BINARY_DIR}/sdk")

set(WHL_SDK whl)
set(TAR_SDK zip)

set(SETUP_PY "${PYTHON_CODE_DIR}/setup.py")
get_filename_component(_compiler_root "${TARSC_RESOLVED_LOCK}" DIRECTORY)
set(COPY_CODE copy_code)
add_custom_target(${COPY_CODE} ALL
        COMMAND ${CMAKE_COMMAND} -E remove_directory ${PYTHON_BUILD_DIR}/tars
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${PYTHON_CODE_DIR}/tars ${PYTHON_BUILD_DIR}/tars
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${PYTHON_CODE_DIR}/script ${PYTHON_BUILD_DIR}/script
        COMMAND ${CMAKE_COMMAND} -E copy "${TARSC_RESOLVED_LOCK}" "${PYTHON_BUILD_DIR}/tars/tarsc.lock"
        COMMAND ${CMAKE_COMMAND} -E make_directory "${PYTHON_BUILD_DIR}/tars/scripts"
        COMMAND ${CMAKE_COMMAND} -E copy "${_compiler_root}/scripts/install-tarsc.sh" "${_compiler_root}/scripts/install-tarsc.ps1" "${PYTHON_BUILD_DIR}/tars/scripts"
        COMMAND ${CMAKE_COMMAND} -E copy ${SETUP_PY} ${PYTHON_BUILD_DIR}
        )

#动态库
add_subdirectory(tarsbind)

#whl
set(PYTHONLIBS_FOUND TRUE)
if (PYTHONLIBS_FOUND)
    IF (WIN32)
        add_custom_command(OUTPUT build_whl
                WORKING_DIRECTORY ${PYTHON_BUILD_DIR}
                COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/release/content
                COMMAND set TARS_SDK_VERSION=${SDK_VERSION} && ${PYTHON_COMMAND} ${SETUP_PY} bdist_wheel --plat-name=${PYTHON_PLATFORM} --python-tag=cp${PYTHON_MAJOR_VERSION}${PYTHON_MINOR_VERSION} --dist-dir=${CMAKE_BINARY_DIR}/release/content
                DEPENDS ${COPY_CODE} ${LIB_NET_CORE} ${TOOL_TARS_PY} ${SETUP_PY})
    ELSEIF (APPLE)
        add_custom_command(OUTPUT build_whl
                WORKING_DIRECTORY ${PYTHON_BUILD_DIR}
                COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/release/content
                COMMAND export TARS_SDK_VERSION=${SDK_VERSION} && ${PYTHON_COMMAND} ${SETUP_PY} bdist_wheel --plat-name=${PYTHON_PLATFORM} --dist-dir=${CMAKE_BINARY_DIR}/release/content  --python-tag=cp${PYTHON_MAJOR_VERSION}${PYTHON_MINOR_VERSION}
                # COMMAND export TARS_SDK_VERSION=${SDK_VERSION} && ${PYTHON_COMMAND} ${SETUP_PY} bdist_wheel --dist-dir=${CMAKE_BINARY_DIR}/release/content  --python-tag=cp${PYTHON_MAJOR_VERSION}${PYTHON_MINOR_VERSION}
                # COMMAND export TARS_SDK_VERSION=${SDK_VERSION} && ${PYTHON_COMMAND} ${SETUP_PY} bdist_wheel --help
                DEPENDS ${COPY_CODE} ${LIB_NET_CORE} ${TOOL_TARS_PY} ${SETUP_PY})
    ELSE()
        add_custom_command(OUTPUT build_whl
                WORKING_DIRECTORY ${PYTHON_BUILD_DIR}
                COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/release/content
                COMMAND export TARS_SDK_VERSION=${SDK_VERSION} && ${PYTHON_COMMAND} ${SETUP_PY} bdist_wheel --plat-name=${PYTHON_PLATFORM} --python-tag=cp${PYTHON_MAJOR_VERSION}${PYTHON_MINOR_VERSION} --dist-dir=${CMAKE_BINARY_DIR}/release/content
                DEPENDS ${COPY_CODE} ${LIB_NET_CORE} ${TOOL_TARS_PY} ${SETUP_PY})
    ENDIF (WIN32)
    
    add_custom_target(${WHL_SDK} ALL DEPENDS build_whl)
    add_dependencies(${WHL_SDK} ${LIB_NET_CORE})
    add_dependencies(${WHL_SDK} ${TOOL_TARS_PY})

    string(TIMESTAMP COMPILE_TIME %Y%m%d%H%M%S)
    set(build_time   ${COMPILE_TIME})
    set(ZIP_FILE "${CMAKE_BINARY_DIR}/release/tars_${SDK_VERSION}_cp${PYTHON_MAJOR_VERSION}${PYTHON_MINOR_VERSION}_${PLATFORM}_x64_${build_time}.zip" )
    
    add_custom_target(${TAR_SDK} ALL
            COMMAND ${CMAKE_COMMAND} -E tar cfv ${ZIP_FILE} content --format=zip
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/release/)
    add_dependencies(${TAR_SDK} ${WHL_SDK})

#     add_custom_target(upload_zip COMMAND python ${PROJECT_SOURCE_DIR}/script/upload_httpserver.py --file=${ZIP_FILE} )
#     add_dependencies(upload_zip ${TAR_SDK})
    
endif ()


