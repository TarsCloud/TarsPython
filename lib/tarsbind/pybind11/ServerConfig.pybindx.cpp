#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "servant/Application.h"

#include "ServerConfig.pybindx.hpp"


namespace py = pybind11;

//typedef tars::ServerConfig ServerConfig;
PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);
void register_ServerConfig_class(py::module &m){
py::class_<ServerConfig  , std::shared_ptr<ServerConfig >   >(m, "ServerConfig")
        .def_readwrite_static("TarsPath", &ServerConfig::TarsPath)
        .def_readwrite_static("Application", &ServerConfig::Application)
        .def_readwrite_static("ServerName", &ServerConfig::ServerName)
        .def_readwrite_static("BasePath", &ServerConfig::BasePath)
        .def_readwrite_static("DataPath", &ServerConfig::DataPath)
        .def_readwrite_static("LocalIp", &ServerConfig::LocalIp)
        .def_readwrite_static("LogPath", &ServerConfig::LogPath)
        .def_readwrite_static("LogSize", &ServerConfig::LogSize)
        .def_readwrite_static("LogNum", &ServerConfig::LogNum)
        .def_readwrite_static("LogLevel", &ServerConfig::LogLevel)
        .def_readwrite_static("Local", &ServerConfig::Local)
        .def_readwrite_static("Node", &ServerConfig::Node)
        .def_readwrite_static("Log", &ServerConfig::Log)
        .def_readwrite_static("Config", &ServerConfig::Config)
        .def_readwrite_static("Notify", &ServerConfig::Notify)
        .def_readwrite_static("ConfigFile", &ServerConfig::ConfigFile)
        .def_readwrite_static("CloseCout", &ServerConfig::CloseCout)
        .def_readwrite_static("ReportFlow", &ServerConfig::ReportFlow)
        .def_readwrite_static("IsCheckSet", &ServerConfig::IsCheckSet)
        .def_readwrite_static("OpenCoroutine", &ServerConfig::OpenCoroutine)
        .def_readwrite_static("CoroutineMemSize", &ServerConfig::CoroutineMemSize)
        .def_readwrite_static("CoroutineStackSize", &ServerConfig::CoroutineStackSize)
        .def_readwrite_static("NetThread", &ServerConfig::NetThread)
        .def_readwrite_static("ManualListen", &ServerConfig::ManualListen)
        .def_readwrite_static("BackPacketLimit", &ServerConfig::BackPacketLimit)
        .def_readwrite_static("BackPacketMin", &ServerConfig::BackPacketMin)
        .def_readwrite_static("BakFlag", &ServerConfig::BakFlag)
        .def_readwrite_static("CA", &ServerConfig::CA)
        .def_readwrite_static("Cert", &ServerConfig::Cert)
        .def_readwrite_static("Key", &ServerConfig::Key)
        .def_readwrite_static("VerifyClient", &ServerConfig::VerifyClient)
        .def_readwrite_static("Ciphers", &ServerConfig::Ciphers)
        .def_readwrite_static("Context", &ServerConfig::Context)
    ;

}
