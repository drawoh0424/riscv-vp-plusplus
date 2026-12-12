#pragma once

#include "dst/dst_config.hpp"
#include "ncl/ncl.hpp"
#include "nipe/nipe.hpp"

#ifdef DST_USE_OPENMP
#include <omp.h>
#endif

#if DST_USE_LOG
#define DST_LOG NCL_LOG
#else
#define DST_LOG \
  if (0) NCL_LOG
#endif
#define DST_LOGW NCL_LOGW
#define DST_LOGE NCL_LOGE

namespace cps {}  // namespace cps
