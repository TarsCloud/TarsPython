FROM debian:bullseye

WORKDIR /root/

ENV DEBIAN_FRONTEND=noninteractive
ARG COPY_SOURCES_LIST=false

# 复制 sources.list 文件
COPY sources.list /etc/apt/sources.list.bak

# 如果构建参数为 true，
RUN if [ "$COPY_SOURCES_LIST" = "true" ]; then cp -rf /etc/apt/sources.list.bak  /etc/apt/sources.list;  fi

# Install
RUN apt update

RUN apt install -y build-essential unzip make cmake flex bison openssl ca-certificates iputils-ping wget curl tcpdump net-tools binutils procps tree iproute2 tzdata localepurge \
    && apt install -y libprotobuf-dev libprotobuf-c-dev zlib1g-dev libssl-dev psmisc telnet \
    && apt autoremove -y python3 \
    && apt clean

RUN locale-gen en_US.utf8
ENV LANG en_US.utf8

# 根据平台类型选择不同版本的Anaconda3下载链接
RUN if [ "$(uname -m)" = "aarch64" ]; then \
        wget https://repo.anaconda.com/archive/Anaconda3-2023.09-0-Linux-aarch64.sh -O Anaconda3.sh ; \
    else \
        wget https://repo.anaconda.com/archive/Anaconda3-2023.09-0-Linux-x86_64.sh -O Anaconda3.sh; \
    fi


RUN chmod a+x Anaconda3.sh \
    && ./Anaconda3.sh -b \
    && rm Anaconda3.sh

ENV PATH=/root/anaconda3/bin/:$PATH

RUN mkdir -p /root/TarsPython/

COPY tarscpp /root/TarsPython/tarscpp

RUN sh /root/TarsPython/tarscpp/scripts/install-tarsc.sh && rm -rf /root/TarsPython/tarscpp/build \
    && mkdir -p /root/TarsPython/tarscpp/build \
    && cd /root/TarsPython/tarscpp/build \
    && cmake .. -DTARS_STD_SHARED_PTR=ON \
    && make -j4 \
    && make install \
    && rm -rf /root/TarsPython/tarscpp/build


