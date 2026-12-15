#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "util/tc_common.h"
//#include "util/tc_progress_timer.h"
#include "TC_ProgressTimer.pybindx.hpp"


namespace py = pybind11;

class TC_ProgressTimer
{
public:
    TC_ProgressTimer()
    {
        start();
    }
    int64_t start()
    {
        _start = tars::TC_Common::now2ms();
        return _start;
    }
    int64_t elapse()
    {
        return (tars::TC_Common::now2ms() - _start);
    }
private:
    int64_t _start;
};


//typedef tars::TC_ProgressTimer TC_ProgressTimer;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);
void register_TC_ProgressTimer_class(py::module &m){
py::class_<TC_ProgressTimer  , std::shared_ptr<TC_ProgressTimer >   >(m, "TC_ProgressTimer")
        .def(py::init< >())
        .def(
            "start",
            (::int64_t(TC_ProgressTimer::*)()) &TC_ProgressTimer::start,
            " "  )
        .def(
            "elapse",
            (::int64_t(TC_ProgressTimer::*)()) &TC_ProgressTimer::elapse,
            " "  )
    ;

}
