
gen_server(tars ${TOOL_TARS_PY})

if(WIN32)
target_compile_options(${TOOL_TARS_PY} PRIVATE /MT)
endif()

target_link_libraries(${TOOL_TARS_PY} tarsparse)
add_dependencies(${TOOL_TARS_PY} thirdparty)
