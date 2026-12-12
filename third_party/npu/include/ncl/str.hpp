#pragma once

#include "std.hpp"

namespace cps {

extern const string HEX_CHARS;
extern const string LEFT_CHARS;
extern const string RIGHT_CHARS;
bool isPair(const char left, const char right);

// Case conversion, as an overloaded function of the stl function
void tolower(string& str);
string tolower(const string& str);
void toupper(string& str);
string toupper(const string& str);

// string truncation and split funcs
string trim(const string& str);
vector<string> split(const string& str, const string& delim = " ,:;\t",
                     bool trim_flag = true);

// string type conversion related
bool str2bool(const string& str);
string bool2str(bool flag);
int64_t str2s64(const string& str);
uint64_t str2u64(const string& str);

template <typename T, typename std::enable_if<
                          !std::is_same<remove_cvref_t<T>, bool>::value &&
                              std::is_integral<remove_cvref_t<T>>::value &&
                              std::is_signed<remove_cvref_t<T>>::value,
                          int>::type = 0>
T str2val(const string& str);
template <typename T, typename std::enable_if<
                          !std::is_same<remove_cvref_t<T>, bool>::value &&
                              std::is_integral<remove_cvref_t<T>>::value &&
                              std::is_unsigned<remove_cvref_t<T>>::value,
                          int>::type = 0>
T str2val(const string& str);
template <typename T,
          typename std::enable_if<
              std::is_floating_point<remove_cvref_t<T>>::value, int>::type = 0>
T str2val(const string& str);
template <typename T,
          typename std::enable_if<
              std::is_same<remove_cvref_t<T>, string>::value, int>::type = 0>
T str2val(const string& str);
template <typename T,
          typename std::enable_if<std::is_same<remove_cvref_t<T>, bool>::value,
                                  int>::type = 0>
T str2val(const string& str);

template <typename T, typename std::enable_if<
                          std::is_arithmetic<remove_cvref_t<T>>::value &&
                              !std::is_same<remove_cvref_t<T>, bool>::value,
                          int>::type = 0>
string val2str(const T& val);
template <typename T,
          typename std::enable_if<std::is_same<remove_cvref_t<T>, bool>::value,
                                  int>::type = 0>
string val2str(const T& val);
template <typename T,
          typename std::enable_if<
              std::is_same<remove_cvref_t<T>, string>::value, int>::type = 0>
string val2str(const T& val);

// vector and string conversion related
template <typename T,
          typename std::enable_if<
              is_vector<typename remove_cvref_t<T>::value_type>::value,
              int>::type = 0>
string vec2str(const T& v, const string& join = ", ", const string& start = "(",
               const string& end = ")");
template <typename T,
          typename std::enable_if<
              !is_vector<typename remove_cvref_t<T>::value_type>::value,
              int>::type = 0>
string vec2str(const T& v, const string& join = ", ", const string& start = "(",
               const string& end = ")");

}  // namespace cps

// for all template implementation file
#include "str_template.hpp"
