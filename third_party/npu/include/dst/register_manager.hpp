#pragma once

#include "dst/npu_config.hpp"
#include "dst/register.hpp"

namespace cps {
namespace dst {

class RegisterManager {
 public:
  explicit RegisterManager(const NpuConfig *npu_cfg);
  virtual ~RegisterManager() = default;

  const NpuConfig *npuConfig() const { return npu_cfg_; };

  Register *reg(int register_id) const;
  int registerCount() const { return registers_.size(); }

  void delayed_write(int register_id, int index, uint32_t val);
  template <typename T>
  void delayed_write(int register_id, int index, vector<T> vec);
  virtual void update();

 protected:
  const NpuConfig *npu_cfg_;
  std::vector<std::unique_ptr<Register>> registers_;
  std::queue<std::tuple<int, int, vector<uint8_t>>> write_info_;
};  // class RegisterManager

}  // namespace dst
}  // namespace cps
