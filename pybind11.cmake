
set(LIB_PYBIND11 "pybind11")

if(MSVC)
    ExternalProject_Add(ADD_${LIB_PYBIND11}
            URL https://github.com/pybind/pybind11/archive/refs/tags/v2.12.0.tar.gz
            DOWNLOAD_DIR ${CMAKE_SOURCE_DIR}/download
            PREFIX ${CMAKE_BINARY_DIR}
            INSTALL_DIR ${CMAKE_SOURCE_DIR}
            CONFIGURE_COMMAND ${CMAKE_COMMAND} . -A X64 -DCMAKE_INSTALL_PREFIX=${CMAKE_BINARY_DIR}/src/${LIB_PYBIND11} -DPYBIND11_TEST=OFF
            SOURCE_DIR ${CMAKE_BINARY_DIR}/src/${LIB_PYBIND11}-lib
            BUILD_IN_SOURCE 1
            BUILD_COMMAND ${CMAKE_COMMAND} --build . --config release
            INSTALL_COMMAND ${CMAKE_COMMAND} --build . --config release --target install
            URL_MD5 891fb7337c45134f18a3eb4d7f6eca25
    )
else(MSVC)
    ExternalProject_Add(ADD_${LIB_PYBIND11}
            # URL https://github.com/pybind/pybind11/archive/refs/tags/v2.12.0.tar.gz
            URL https://github.com/pybind/pybind11/archive/refs/tags/v2.13.6.tar.gz
            DOWNLOAD_DIR ${CMAKE_SOURCE_DIR}/download
            PREFIX ${CMAKE_BINARY_DIR}
            INSTALL_DIR ${CMAKE_SOURCE_DIR}
            CONFIGURE_COMMAND ${CMAKE_COMMAND} . -DCMAKE_INSTALL_PREFIX=${CMAKE_BINARY_DIR}/src/${LIB_PYBIND11} -DPYBIND11_TEST=OFF
            SOURCE_DIR ${CMAKE_BINARY_DIR}/src/${LIB_PYBIND11}-lib
            BUILD_IN_SOURCE 1
            BUILD_COMMAND make
            INSTALL_COMMAND make install
            # URL_MD5 891fb7337c45134f18a3eb4d7f6eca25
            URL_MD5 a04dead9c83edae6d84e2e343da7feeb
    )
endif(MSVC)

add_dependencies(thirdparty ADD_${LIB_PYBIND11})
