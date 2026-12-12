
namespace cps {

extern std::mt19937_64 g_rand_engine;

// random integer data
template <typename T,
          typename std::enable_if<std::is_integral<T>::value, bool>::type>
T random(T low, T high) {
  std::uniform_int_distribution<T> dis(low, high);

  return dis(g_rand_engine);
}

template <typename T,
          typename std::enable_if<std::is_integral<T>::value, bool>::type>
void random(T* data, uint64_t size, T low, T high) {
  std::uniform_int_distribution<T> dis(low, high);

  for (auto i = 0U; i < size; i++) {
    data[i] = dis(g_rand_engine);
  }
}

// random float data
template <typename T,
          typename std::enable_if<std::is_floating_point<T>::value, bool>::type>
T random(T low, T high) {
  std::uniform_real_distribution<T> dis(low, high);

  return dis(g_rand_engine);
}

template <typename T,
          typename std::enable_if<std::is_floating_point<T>::value, bool>::type>
void random(T* data, uint64_t size, T low, T high) {
  std::uniform_real_distribution<T> dis(low, high);

  for (auto i = 0U; i < size; i++) {
    data[i] = dis(g_rand_engine);
  }
}

// random float16 data
template <typename T,
          typename std::enable_if<std::is_same<T, float16>::value, bool>::type>
T random(T low, T high) {
  float f32_low = low;
  float f32_high = high;
  std::uniform_real_distribution<float> dis(f32_low, f32_high);

  return T(dis(g_rand_engine));
}

template <typename T,
          typename std::enable_if<std::is_same<T, float16>::value, bool>::type>
void random(T* data, uint64_t size, T low, T high) {
  float f32_low = low;
  float f32_high = high;
  std::uniform_real_distribution<float> dis(f32_low, f32_high);

  for (auto i = 0U; i < size; i++) {
    data[i] = T(dis(g_rand_engine));
  }
}
}  // namespace cps
