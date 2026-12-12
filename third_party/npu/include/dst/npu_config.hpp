#pragma once

#include "dst/basis.hpp"

namespace cps {
namespace dst {

class NpuConfig {
 public:
  using config_value_t = any;
  using config_map_t = unordered_map<int, config_value_t>;

  template <
      typename T,
      typename std::enable_if<
          !std::is_base_of<NpuConfig, typename std::decay<T>::type>::value,
          bool>::type = true>
  explicit NpuConfig(T &&init) : config_map_(std::forward<T>(init)) {
    static_assert(std::is_constructible<config_map_t, T>::value,
                  "Paramerter init can't be used to construct config_map_t");
  }
  virtual ~NpuConfig() = default;

  virtual const config_value_t &getConfig(int config_id) const;
  virtual bool hasConfig(int config_id) const;

 protected:
  virtual void setConfig(int config_id, const config_value_t &config_value);

 private:
  config_map_t config_map_;
};  // class NpuConfig

}  // namespace dst
}  // namespace cps
