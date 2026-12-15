#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>
#include "util/tc_common.h"
//#include "util/tc_progress_timer.h"
#include "TC_ProgressTimerU.pybindx.hpp"


namespace py = pybind11;

//统计时间
class TC_ProgressTimerU
{
public:
    TC_ProgressTimerU()
    {
        start();
    }
    int64_t start()
    {
        _start = tars::TC_Common::now2us();
        return _start;
    }
    int64_t elapse()
    {
        return (tars::TC_Common::now2us() - _start);
    }
private:
    int64_t _start;
};


//typedef tars::TC_ProgressTimerU TC_ProgressTimerU;

PYBIND11_DECLARE_HOLDER_TYPE(T, std::shared_ptr<T>);
void register_TC_ProgressTimerU_class(py::module &m){
py::class_<TC_ProgressTimerU  , std::shared_ptr<TC_ProgressTimerU >   >(m, "TC_ProgressTimerU")
        .def(py::init< >())
        .def(
            "start",
            (::int64_t(TC_ProgressTimerU::*)()) &TC_ProgressTimerU::start,
            " "  )
        .def(
            "elapse",
            (::int64_t(TC_ProgressTimerU::*)()) &TC_ProgressTimerU::elapse,
            " "  )
    ;

}

