#pragma once

#include "ncl/ncl.hpp"
#include "nipe_config.hpp"

#if NIPE_USE_LOG
#define NIPE_LOG NCL_LOG
#else
#define NIPE_LOG \
  if (0) NCL_LOG
#endif
#define NIPE_LOGW NCL_LOGW
#define NIPE_LOGE NCL_LOGE

namespace cps {
namespace nipe {

enum class InstFileType {
  BIN = 0,
  ASM,
  NUM,
};

string getInstFileTypeName(InstFileType inst_file_type);
InstFileType getInstFileType(const string &file_type);

vector<string> getInstFileTypeList();

InstFileType estimateInstFileType(const char *data, int64_t size);
InstFileType estimateInstFileType(const string &filename);

enum class TargetType {
  NPUV1 = 0,
  NPUV2,
  NUM,
};

TargetType getTargetType(const string &input_target);

// currently supported NPUV1
vector<string> getSupportedTargetList();

}  // namespace nipe
}  // namespace cps
