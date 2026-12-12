
#pragma once

#include "std.hpp"

namespace cps {

long getPageSize();
int getCpuNum();
int getThreadNum();
void setThreadNum(int num_thread);

vector<uint8_t> readPhyAddr(uint64_t phy_addr, uint64_t nbytes);
uint32_t readPhyAddr(uint64_t phy_addr);
void writePhyAddr(uint64_t phy_addr, const uint8_t *data, uint64_t nbytes);
void writePhyAddr(uint64_t phy_addr, uint32_t data);

#if __cplusplus >= 201103L
template <typename... Args>
void unused(Args &&...args) {
  (void)(sizeof...(args));
}
#endif

// align pointer and size
template <typename T>
T *alignPtr(T *ptr, int n = (int)sizeof(T)) {
  return (T *)(((size_t)ptr + n - 1) & -n);
}
int64_t alignSizeUp(int64_t sz, int n);
int64_t alignSizeDown(int64_t sz, int n);

// calculate spent time, there two kind of APIs to calculate:
// 1. use gettimeofday
// 2. use chrono::high_resolution_clock
enum class TimeUnit { day, hour, min, s, ms, us, ns, NUM };
void timeBegin(struct timeval &begin);
float timeEnd(const struct timeval &begin, TimeUnit type = TimeUnit::ms);
std::chrono::time_point<std::chrono::high_resolution_clock> timeBegin();
float timeEnd(
    const std::chrono::time_point<std::chrono::high_resolution_clock> &t1,
    TimeUnit type = TimeUnit::ms);
int64_t getTimePointNs();
int64_t getTimePointUs();
void sleep(int n, TimeUnit type = TimeUnit::s);

#if NCL_USE_TIMING
#define NCL_TB(func) auto func##__start__time = cps::timeBegin();
#define NCL_TE(func)                \
  NCL_LOG << #func << " use time: " \
          << cps::timeEnd(func##__start__time, cps::TimeUnit::ms) << "ms";
#define NCL_TE_NS(func)             \
  NCL_LOG << #func << " use time: " \
          << cps::timeEnd(func##__start__time, cps::TimeUnit::ns) << "ns";
#define NCL_TE_US(func)             \
  NCL_LOG << #func << " use time: " \
          << cps::timeEnd(func##__start__time, cps::TimeUnit::us) << "us";
#define NCL_TE_MS(func)             \
  NCL_LOG << #func << " use time: " \
          << cps::timeEnd(func##__start__time, cps::TimeUnit::ms) << "ms";
#define NCL_TE_S(func)              \
  NCL_LOG << #func << " use time: " \
          << cps::timeEnd(func##__start__time, cps::TimeUnit::s) << "s";
#else
#define NCL_TB(func)
#define NCL_TE(func)
#define NCL_TE_NS(func)
#define NCL_TE_US(func)
#define NCL_TE_MS(func)
#define NCL_TE_S(func)
#endif

// get memory size in human readable form
enum class MemUnit { PB, TB, GB, MB, KB, B, NUM };
uint64_t getMemUnitSize(MemUnit unit = MemUnit::MB);
string getMemStr(uint64_t size);
float getMemSize(const string &str, MemUnit unit = MemUnit::MB);

pid_t gettid();

string getHomePath();

void seed(uint64_t seed);

// clang-format off
// random related functions
// random integer data
template <typename T, typename std::enable_if<std::is_integral<T>::value, bool>::type = true>
T random(T low = std::numeric_limits<T>::lowest(), T high = std::numeric_limits<T>::max());
template <typename T, typename std::enable_if<std::is_integral<T>::value, bool>::type = true>
void random(T *data, uint64_t size, T low = std::numeric_limits<T>::lowest(),
            T high = std::numeric_limits<T>::max());

// random float data
template <typename T, typename std::enable_if<std::is_floating_point<T>::value, bool>::type = true>
T random(T low = std::numeric_limits<T>::lowest(), T high = std::numeric_limits<T>::max());
template <typename T, typename std::enable_if<std::is_floating_point<T>::value, bool>::type = true>
void random(T *data, uint64_t size, T low = std::numeric_limits<T>::lowest(),
            T high = std::numeric_limits<T>::max());

// random float16 data
template <typename T, typename std::enable_if<std::is_same<T, float16>::value, bool>::type = true>
T random(T low = HALF_LOWEST, T high = HALF_MAX);
template <typename T, typename std::enable_if<std::is_same<T, float16>::value, bool>::type = true>
void random(T *data, uint64_t size, T low = HALF_LOWEST, T high = HALF_MAX);
// clang-format on

vector<std::tuple<int64_t, int8_t, int8_t>> diff(const int8_t *left,
                                                 const int8_t *right,
                                                 int64_t num,
                                                 int8_t epsilon = 0);

vector<std::tuple<int64_t, uint8_t, uint8_t>> diff(const uint8_t *left,
                                                   const uint8_t *right,
                                                   int64_t num,
                                                   uint8_t epsilon = 0);

vector<std::tuple<int64_t, float, float>> diff(const float *left,
                                               const float *right, int64_t num,
                                               float epsilon = 1e-6);

vector<std::tuple<int64_t, float16, float16>> diff(
    const float16 *left, const float16 *right, int64_t num,
    float16 epsilon = (float16)1e-3);

}  // namespace cps

// for all template implementation file
#include "misc_template.hpp"
