#pragma once

#include "dst/npuv2/npuv2_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class ConvCfg3InstRunner final : public Npuv2InstRunner {
 public:
  ConvCfg3InstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~ConvCfg3InstRunner() = default;

  static unique_ptr<ConvCfg3InstRunner> create(BankManager *bm,
                                               const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;
  void updateStaticMembers() const;

 public:
  static uint64_t opcode_;
  static uint64_t optype_;
  static uint64_t cfg_type_;
  static uint64_t reuse_opt_en_;
  static uint64_t dil_addr_jump_;
  static uint64_t ic_rsh_;
  static uint64_t oc_rsh_;
  static uint64_t bias_offset_;
  static uint64_t add_bias_;
  static uint64_t offset_;
  static uint64_t offset_per_channel_;
  static uint64_t act_type_;
  static uint64_t pad_value_;

  static const nipe::npuv2::ConvCfg3InstData *s_inst_data_;
};  // class ConvCfg3InstRunner

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
