FROM ruanshudong/tars-python-compiler

WORKDIR /root/

RUN mkdir -p /root/TarsPython/

## 编译涉及到的文件
COPY tarscpp/cmake/CheckTarsc.cmake /root/TarsPython/tarscpp/cmake/CheckTarsc.cmake
COPY tarscpp/scripts /root/TarsPython/tarscpp/scripts
COPY tarscpp/tarsc.lock /root/TarsPython/tarscpp/tarsc.lock
RUN sh /root/TarsPython/tarscpp/scripts/install-tarsc.sh
COPY lib /root/TarsPython/lib
COPY src /root/TarsPython/src
COPY CMakeLists.txt /root/TarsPython/CMakeLists.txt
COPY pybind11.cmake /root/TarsPython/pybind11.cmake

RUN mkdir /root/whl

RUN conda create -n py3.7 python=3.7 -y \
    && pip install setuptools wheel \
    && rm -rf /root/TarsPython/build3.7 \
    && mkdir -p /root/TarsPython/build3.7 \
    && cd /root/TarsPython/build3.7 \
    && conda run -n py3.7 cmake .. -DTARS_MYSQL=OFF\
    && make -j4 \
    && cp release/content/*.whl /root/whl/ \
    && rm -rf /root/TarsPython/build3.7 \
    && conda env remove --name py3.7

RUN conda create -n py3.8 python=3.8 -y \
    && pip install setuptools wheel \
    && rm -rf /root/TarsPython/build3.8 \
    && mkdir -p /root/TarsPython/build3.8 \
    && cd /root/TarsPython/build3.8 \
    && conda run -n py3.8 cmake .. -DTARS_MYSQL=OFF\
    && make -j4 \
    && cp release/content/*.whl /root/whl/ \
    && rm -rf /root/TarsPython/build3.8 \
    && conda env remove --name py3.8

RUN conda create -n py3.9 python=3.9 -y \
    && pip install setuptools wheel \
    && mkdir -p /root/TarsPython/build3.9 \
    && cd /root/TarsPython/build3.9 \
    && conda run -n py3.9 cmake .. -DTARS_MYSQL=OFF\
    && make -j4 \
    && cp release/content/*.whl /root/whl/ \
    && rm -rf /root/TarsPython/build3.9 \
    && conda env remove --name py3.9


RUN conda create -n py3.10 python=3.10 -y \
    && pip install setuptools wheel \
    && mkdir -p /root/TarsPython/build3.10 \
    && cd /root/TarsPython/build3.10 \
    && conda run -n py3.10 cmake .. -DTARS_MYSQL=OFF\
    && make -j4 \
    && cp release/content/*.whl /root/whl/ \
    && rm -rf /root/TarsPython/build3.10 \
    && conda env remove --name py3.10

RUN conda create -n py3.11 python=3.11 -y \
    && pip install setuptools wheel \
    && mkdir -p /root/TarsPython/build3.11 \
    && cd /root/TarsPython/build3.11 \
    && conda run -n py3.11 cmake .. -DTARS_MYSQL=OFF\
    && make -j4 \
    && cp release/content/*.whl /root/whl/ \
    && rm -rf /root/TarsPython/build3.11 \
    && conda env remove --name py3.11

RUN conda create -n py3.12 python=3.12 -y \
    && pip install setuptools wheel \
    && mkdir -p /root/TarsPython/build3.12 \
    && cd /root/TarsPython/build3.12 \
    && conda run -n py3.12 cmake .. -DTARS_MYSQL=OFF\
    && make -j4 \
    && cp release/content/*.whl /root/whl/ \
    && rm -rf /root/TarsPython/build3.12 \
    && conda env remove --name py3.12

RUN tar czf whl.tgz whl

