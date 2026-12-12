namespace cps {

template <typename T, typename std::enable_if<
                          !std::is_same<remove_cvref_t<T>, bool>::value &&
                              std::is_integral<remove_cvref_t<T>>::value &&
                              std::is_signed<remove_cvref_t<T>>::value,
                          int>::type>
T str2val(const string& str) {
  return static_cast<T>(str2s64(str));
}

template <typename T, typename std::enable_if<
                          !std::is_same<remove_cvref_t<T>, bool>::value &&
                              std::is_integral<remove_cvref_t<T>>::value &&
                              std::is_unsigned<remove_cvref_t<T>>::value,
                          int>::type>
T str2val(const string& str) {
  return static_cast<T>(str2u64(str));
}

template <typename T,
          typename std::enable_if<
              std::is_floating_point<remove_cvref_t<T>>::value, int>::type>
T str2val(const string& str) {
  T val = T();
  try {
    if (std::is_same<remove_cvref_t<T>, float>::value) {
      val = static_cast<T>(std::stof(str));
    } else {
      val = static_cast<T>(std::stod(str));
    }
  } catch (std::invalid_argument const& ex) {
    NCL_LOGE << "str2val " << str
             << " failed, throw an std::invalid_argument exception: "
             << ex.what();
  } catch (std::out_of_range const& ex) {
    NCL_LOGE << "str2val " << str
             << " failed, throw an std::out_of_range exception: " << ex.what();
  }
  return val;
}

template <typename T,
          typename std::enable_if<
              std::is_same<remove_cvref_t<T>, string>::value, int>::type>
T str2val(const string& str) {
  return str;
}

template <typename T,
          typename std::enable_if<std::is_same<remove_cvref_t<T>, bool>::value,
                                  int>::type>
T str2val(const string& str) {
  return str2bool(str);
}

template <typename T, typename std::enable_if<
                          std::is_arithmetic<remove_cvref_t<T>>::value &&
                              !std::is_same<remove_cvref_t<T>, bool>::value,
                          int>::type>
string val2str(const T& val) {
  return to_string(val);
}

template <typename T,
          typename std::enable_if<std::is_same<remove_cvref_t<T>, bool>::value,
                                  int>::type>
string val2str(const T& val) {
  return bool2str(val);
}

template <typename T,
          typename std::enable_if<
              std::is_same<remove_cvref_t<T>, string>::value, int>::type>
string val2str(const T& val) {
  return val;
}

template <
    typename T,
    typename std::enable_if<
        is_vector<typename remove_cvref_t<T>::value_type>::value, int>::type>
string vec2str(const T& v, const string& join, const string& start,
               const string& end) {
  string str = start;
  const auto N = v.size();

  for (auto i = 0U; i < N; i++) {
    const auto& e = v[i];

    str += vec2str(e, join, start, end);

    if (i != N - 1) {
      str += join;
    }
  }

  str += end;
  return str;
}

template <
    typename T,
    typename std::enable_if<
        !is_vector<typename remove_cvref_t<T>::value_type>::value, int>::type>
string vec2str(const T& v, const string& join, const string& start,
               const string& end) {
  string str = start;

  const auto N = v.size();
  for (auto i = 0U; i < N; i++) {
    const auto& e = v[i];

    str += val2str<typename T::value_type>(e);

    if (i != N - 1) {
      str += join;
    }
  }

  str += end;
  return str;
}

}  // namespace cps
