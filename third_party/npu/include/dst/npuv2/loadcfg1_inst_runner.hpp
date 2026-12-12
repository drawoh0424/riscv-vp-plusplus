#pragma once

#include "dst/npuv2/npuv2_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class LoadCfg1InstRunner final : public Npuv2InstRunner {
 public:
  LoadCfg1InstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~LoadCfg1InstRunner() = default;

  static unique_ptr<LoadCfg1InstRunner> create(BankManager *bm,
                                               const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;
  void updateStaticMembers() const;

 public:
  static uint64_t opcode_;
  static uint64_t optype_;
  static uint64_t cfg_type_;
  static uint64_t scale_;
  static uint64_t offset_;
  static uint64_t uint8_glb_;
  static uint64_t uint8_loc_;
  static uint64_t load_type_;
  static uint64_t ratio_w_;
  static uint64_t ratio_h_;
  static uint64_t kernel_w_;
  static uint64_t stride_w_;
  static uint64_t pad_left_;
  static uint64_t pad_right_;

  static const nipe::npuv2::LoadCfg1InstData *s_inst_data_;
};  // class LoadCfg1InstRunner

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
