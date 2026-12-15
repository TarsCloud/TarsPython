#pragma once

namespace py = pybind11;
void register_BasePacket_class(py::module &m);
void register_RequestPacket_class(py::module &m);
void register_ResponsePacket_class(py::module &m);
