#pragma once

#include "ncl_config.hpp"
#include "std.hpp"

namespace cps {

enum class TimeStrFmt {
  Normal,      // format is like: 2022-08-26 10:04:29
  AsFileName,  // format is like: 2022_08_26_10_04_29
};

// format is like: 2022-08-26 10:04:29
// note that it's thread unsafe function
std::string getCurrentTimeStr(TimeStrFmt fmt = TimeStrFmt::Normal);

enum LogRank { INFO, WARNING, ERROR };

void initLogger(const std::string& log_file);

class Logger {
 private:
  const static std::array<std::string, 3> logRankName;
  static std::ofstream logOfs;

  static std::ostream& getStream(LogRank log_rank);

 public:
  Logger(LogRank log_rank);
  ~Logger();

  std::ostream& start(const char* func_name, const char* file_name, int line);

  friend void initLogger(const std::string& log_file);

 private:
  LogRank log_rank_;
  std::ios_base::fmtflags old_flags_;
};

}  // namespace cps

#define NCL_LOG cps::Logger(cps::INFO).start(__FUNCTION__, __FILE__, __LINE__)
#define NCL_LOGW \
  cps::Logger(cps::WARNING).start(__FUNCTION__, __FILE__, __LINE__)
#define NCL_LOGE cps::Logger(cps::ERROR).start(__FUNCTION__, __FILE__, __LINE__)

#define NCL_ASSERT assert

#define NCL_CHECK(a)                      \
  if (!(a)) {                             \
    NCL_LOGE << #a << " CHECK failed!\n"; \
    abort();                              \
  }

#define NCL_CHECK_NOTNULL(a)                      \
  if (NULL == (a)) {                              \
    NCL_LOGE << #a << " CHECK_NOTNULL failed!\n"; \
    abort();                                      \
  }

#define NCL_CHECK_NULL(a)                      \
  if (NULL != (a)) {                           \
    NCL_LOGE << #a << " CHECK_NULL failed!\n"; \
    abort();                                   \
  }

#define NCL_CHECK_EQ(a, b)                                \
  if (!((a) == (b))) {                                    \
    NCL_LOGE << #a << " CHECK_EQ " << #b << " failed!\n"; \
    abort();                                              \
  }

#define NCL_CHECK_NE(a, b)                                \
  if (!((a) != (b))) {                                    \
    NCL_LOGE << #a << " CHECK_NE " << #b << " failed!\n"; \
    abort();                                              \
  }

#define NCL_CHECK_LT(a, b)                                \
  if (!((a) < (b))) {                                     \
    NCL_LOGE << #a << " CHECK_LT " << #b << " failed!\n"; \
    abort();                                              \
  }

#define NCL_CHECK_GT(a, b)                                \
  if (!((a) > (b))) {                                     \
    NCL_LOGE << #a << " CHECK_GT " << #b << " failed!\n"; \
    abort();                                              \
  }

#define NCL_CHECK_LE(a, b)                                \
  if (!((a) <= (b))) {                                    \
    NCL_LOGE << #a << " CHECK_LE " << #b << " failed!\n"; \
    abort();                                              \
  }

#define NCL_CHECK_GE(a, b)                                \
  if (!((a) >= (b))) {                                    \
    NCL_LOGE << #a << " CHECK_GE " << #b << " failed!\n"; \
    abort();                                              \
  }

#define NCL_CHECK_DOUBLE_EQ(a, b)                \
  do {                                           \
    NCL_CHECK_LE((a), (b) + 0.000000000000001L); \
    NCL_CHECK_GE((a), (b)-0.000000000000001L);   \
  } while (0)
