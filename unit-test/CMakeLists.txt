

set(PROTO_DIR "${CMAKE_SOURCE_DIR}/proto")

gen_tars(tars)
##生成tars
#gen_tars_files(TARGET tars_proto
#        DESTINATION ${PROTO_DIR}/
#        SOURCE ${PROTO_DIR}/
#        INCLUDE ${PROTO_DIR}/
#        MATCH_FILE  Hello.tars
#        FILES TARS_FILES_PROTO
#        )
#
#FILE(GLOB_RECURSE UTIL_LIB_SRCS "*.c" "*.cc" "*.cpp")
#
# 生成链接库
#add_library(${LIB_DT_MERGE} ${UTIL_LIB_SRCS} ${TARS_FILES_PROTO})
#target_include_directories(${LIB_DT_MERGE} PUBLIC
#        # The location of the headers before installation
#        $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/include/proto>
#        )
#add_dependencies(${LIB_DT_MERGE} tars_proto )

#数据库依赖
########################################## mysql 数据库操作代码 #####################




