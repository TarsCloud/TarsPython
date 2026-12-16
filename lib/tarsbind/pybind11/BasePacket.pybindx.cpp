#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
//#include "tup-linux-c++/BasePacketF.h"

#include "tup/RequestF.h"
#include "BasePacket.pybindx.hpp"

namespace py = pybind11;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);
typedef std::string _std_string;


class RequestPacket_Overloads : public tars::RequestPacket{
public:

};

void register_RequestPacket_class(py::module &m){
    py::class_<tars::RequestPacket , RequestPacket_Overloads , std::shared_ptr<tars::RequestPacket >   >(m, "RequestPacket")
        .def(py::init< >())
        .def_readwrite("iVersion", &tars::RequestPacket::iVersion)
        .def_readwrite("cPacketType", &tars::RequestPacket::cPacketType)
        .def_readwrite("iMessageType", &tars::RequestPacket::iMessageType)
        .def_readwrite("iRequestId", &tars::RequestPacket::iRequestId)
        .def_readwrite("sServantName", &tars::RequestPacket::sServantName)
        .def_readwrite("sFuncName", &tars::RequestPacket::sFuncName)
        .def_readwrite("sBuffer", &tars::RequestPacket::sBuffer)
        .def_readwrite("iTimeout", &tars::RequestPacket::iTimeout)
        .def_readwrite("context", &tars::RequestPacket::context)
        .def_readwrite("status", &tars::RequestPacket::status)
        .def_static(
            "className",
            (std::string(*)()) &tars::RequestPacket::className,
            " "  )

        .def ("buffer",[](tars::RequestPacket & self){
                  return py::bytes(self.sBuffer.data(), self.sBuffer.size() );
              }
        )
        .def_static(
            "MD5",
            (std::string(*)()) &tars::RequestPacket::MD5,
            " "  )
        .def(
            "resetDefautlt",
            (void(tars::RequestPacket::*)()) &tars::RequestPacket::resetDefautlt,
            " "  )
        .def(
            "writeToJson",
            (::tars::JsonValueObjPtr(tars::RequestPacket::*)() const ) &tars::RequestPacket::writeToJson,
            " "  )
        .def(
            "writeToJsonString",
            (std::string(tars::RequestPacket::*)() const ) &tars::RequestPacket::writeToJsonString,
            " "  )
        .def(
            "readFromJson",
            (void(tars::RequestPacket::*)(::tars::JsonValuePtr const &, bool)) &tars::RequestPacket::readFromJson,
            " " , py::arg("p"), py::arg("isRequire") = true )
        .def(
            "readFromJsonString",
            (void(tars::RequestPacket::*)(std::string const &)) &tars::RequestPacket::readFromJsonString,
            " " , py::arg("str") )
        ;
}


class ResponsePacket_Overloads : public tars::ResponsePacket{
public:

};

void register_ResponsePacket_class(py::module &m){
    py::class_<tars::ResponsePacket , ResponsePacket_Overloads , std::shared_ptr<tars::ResponsePacket >   >(m, "ResponsePacket")
        .def(py::init< >())
        .def_readwrite("iVersion", &tars::ResponsePacket::iVersion)
        .def_readwrite("cPacketType", &tars::ResponsePacket::cPacketType)
        .def_readwrite("iMessageType", &tars::ResponsePacket::iMessageType)
        .def_readwrite("iRequestId", &tars::ResponsePacket::iRequestId)
        .def_readwrite("iRet", &tars::ResponsePacket::iRet)
        .def_readwrite("sBuffer", &tars::ResponsePacket::sBuffer)
        .def_readwrite("sResultDesc", &tars::ResponsePacket::sResultDesc)
        .def_readwrite("context", &tars::ResponsePacket::context)
        .def_readwrite("status", &tars::ResponsePacket::status)
        .def_static(
            "className",
            (std::string(*)()) &tars::ResponsePacket::className,
            " "  )

        .def ("buffer",[](tars::ResponsePacket & self){
                  return py::bytes(self.sBuffer.data(), self.sBuffer.size() );
              }
        )
        .def_static(
            "MD5",
            (std::string(*)()) &tars::ResponsePacket::MD5,
            " "  )
        .def(
            "resetDefautlt",
            (void(tars::ResponsePacket::*)()) &tars::ResponsePacket::resetDefautlt,
            " "  )
        .def(
            "writeToJson",
            (::tars::JsonValueObjPtr(tars::ResponsePacket::*)() const ) &tars::ResponsePacket::writeToJson,
            " "  )
        .def(
            "writeToJsonString",
            (std::string(tars::ResponsePacket::*)() const ) &tars::ResponsePacket::writeToJsonString,
            " "  )
        .def(
            "readFromJson",
            (void(tars::ResponsePacket::*)(::tars::JsonValuePtr const &, bool)) &tars::ResponsePacket::readFromJson,
            " " , py::arg("p"), py::arg("isRequire") = true )
        .def(
            "readFromJsonString",
            (void(tars::ResponsePacket::*)(std::string const &)) &tars::ResponsePacket::readFromJsonString,
            " " , py::arg("str") )
        ;
}
