#pragma once

#include "dst/inst_runner.hpp"

namespace cps {
namespace dst {

template <typename inst_runner_creator_t>
class InstRunnerRegistry {
 public:
  virtual ~InstRunnerRegistry() = default;

 public:
  bool registerInstRunnerCreatorByInstType(uint32_t inst_type,
                                           inst_runner_creator_t inst_creator) {
    auto it = inst_type2creator_map_.find(inst_type);
    if (it != inst_type2creator_map_.end()) {
      DST_LOGE << "The inst data creator of inst type " << inst_type
               << " has been registored";
    }
    inst_type2creator_map_[inst_type] = inst_creator;
    return true;
  }

 public:
  template <typename... Targs>
  unique_ptr<InstRunner> createInstRunnerWithInstData(BankManager *bm,
                                                      nipe::InstData *inst_data,
                                                      Targs... args) const {
    if (inst_data == nullptr) {
      DST_LOGE << "Invalid inst_data nullptr";
    }
    auto inst_type = inst_data->getInstType();
    auto it = inst_type2creator_map_.find(inst_type);
    if (it == inst_type2creator_map_.end()) {
      DST_LOGE << "Invalid inst type " << inst_type
               << ", the inst creator is not registered";
    }
    return (it->second)(bm, inst_data, args...);
  }

 protected:
  InstRunnerRegistry() = default;

 protected:
  std::unordered_map<uint64_t, inst_runner_creator_t> inst_type2creator_map_;
};  // class InstRunnerRegistry

}  // namespace dst
}  // namespace cps
