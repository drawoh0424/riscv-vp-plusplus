#pragma once

#include "dst/npuv2/npuv2_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class LoadCfg0InstRunner final : public Npuv2InstRunner {
 public:
  LoadCfg0InstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~LoadCfg0InstRunner() = default;

  static unique_ptr<LoadCfg0InstRunner> create(BankManager *bm,
                                               const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;
  void updateStaticMembers() const;

 public:
  static uint64_t opcode_;
  static uint64_t optype_;
  static uint64_t cfg_type_;
  static uint64_t line_num_;
  static uint64_t line_size_;
  static uint64_t loc_step_;
  static uint64_t glb_step_;

  static const nipe::npuv2::LoadCfg0InstData *s_inst_data_;
};  // class LoadCfg0InstRunner

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
