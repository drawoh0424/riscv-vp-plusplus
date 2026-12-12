#pragma once

#include <dirent.h>
#include <fcntl.h>
#include <getopt.h>
#include <pwd.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <bitset>
#include <cassert>
#include <cfenv>
#include <cfloat>
#include <chrono>
#include <climits>
#include <cmath>
#include <cstdint>
#include <ctime>
#include <deque>
#include <fstream>
#include <functional>
#include <future>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <limits>
#include <list>
#include <map>
#include <memory>
#include <mutex>
#include <queue>
#include <random>
#include <regex>
#include <set>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <string>
#include <thread>
#include <tuple>
#include <type_traits>
#include <typeindex>
#include <typeinfo>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// clang-format off
#include <omp.h>

#if defined __aarch64__
#include <arm_neon.h>
#endif
// clang-format on

#ifdef _OPENMP
#define CPS_PRAGMA(X) _Pragma(#X)
#define CPS_OMP_PARALLEL_AUTO() CPS_PRAGMA(omp parallel for num_threads(getThreadNum()))
#define CPS_OMP_PARALLEL_SET(t) CPS_PRAGMA(omp parallel for num_threads(t))
#define CPS_OMP_SECTIONS CPS_PRAGMA(omp parallel sections)
#define CPS_OMP_SECTION CPS_PRAGMA(omp section)
#else
#define CPS_OMP_PARALLEL_AUTO()
#define CPS_OMP_PARALLEL_SET(t)
#define CPS_OMP_SECTIONS
#define CPS_OMP_SECTION
#endif

// NOTE: logger is basis of project, so put it in this file
#include "half.hpp"
#include "logger.hpp"

#define HALF_MAX std::numeric_limits<half_float::half>::max()
// Smallest positive normal value.
#define HALF_MIN std::numeric_limits<half_float::half>::min()
// Smallest finite value.
#define HALF_LOWEST std::numeric_limits<half_float::half>::lowest()

#define NCL_ALWAYS_INLINE inline __attribute__((always_inline))

#ifdef __GNUC__
#define NCL_UNUSED(x) NCL_UNUSED_##x __attribute__((__unused__))
#else
#define NCL_UNUSED(x) NCL_UNUSED_##x
#endif

#if __cplusplus >= 201402L
using std::make_unique;
#else
template <typename T, typename... Args>
std::unique_ptr<T> make_unique(Args &&...args) {
  return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}
#endif

#if __cplusplus >= 201703L
#include <any>
using std::any;
#else
#include "any.hpp"
using open_source::any;
#endif

#if __cplusplus >= 201703L
#include <optional>
using std::nullopt;
using std::optional;
#else
#include "optional.hpp"
using tl::nullopt;
using tl::optional;
#endif

namespace cps {

using std::cerr;
using std::cin;
using std::cout;
using std::endl;

using std::array;
using std::bitset;
using std::deque;
using std::list;
using std::map;
using std::pair;
using std::regex;
using std::set;
using std::string;
using std::tuple;
using std::unordered_map;
using std::unordered_set;
using std::vector;

using std::forward;
using std::make_pair;
using std::make_shared;
using std::move;
using std::shared_ptr;
using std::unique_ptr;

using std::back_inserter;
using std::front_inserter;

using std::fstream;
using std::ifstream;
using std::istream;
using std::ofstream;
using std::ostream;
using std::stringstream;

using std::async;
using std::function;
using std::mutex;
using std::thread;

using std::stod;
using std::stof;
using std::stoi;
using std::stol;
using std::stoul;
using std::to_string;

using std::dec;
using std::hex;
using std::left;
using std::oct;
using std::setfill;
using std::setw;

using float16 = half_float::half;

template <typename E>
constexpr typename std::underlying_type<E>::type E2I(E e) noexcept {
  return static_cast<typename std::underlying_type<E>::type>(e);
}

// judge whether is vector
template <typename T>
struct is_vector : std::false_type {};
template <typename Element, typename Allocator>
struct is_vector<vector<Element, Allocator>> : std::true_type {};

template <typename T>
struct remove_cvref {
  typedef typename std::remove_cv<typename std::remove_reference<T>::type>::type
      type;
};
template <typename T>
using remove_cvref_t = typename remove_cvref<T>::type;

// clang-format off
enum class RunMode {
  Naive,
  SIMD,
  NUM
};
extern const array<string, E2I(RunMode::NUM)> RunModeName;
// clang-format on

}  // namespace cps
