#pragma once

#include "dst/npuv2/npuv2_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class ConvCfg0InstRunner final : public Npuv2InstRunner {
 public:
  ConvCfg0InstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~ConvCfg0InstRunner() = default;

  static unique_ptr<ConvCfg0InstRunner> create(BankManager *bm,
                                               const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;
  void updateStaticMembers() const;

 public:
  static uint64_t opcode_;
  static uint64_t optype_;
  static uint64_t cfg_type_;
  static uint64_t wgt_w_addr_jump_;
  static uint64_t stride_h_next_;
  static uint64_t bid_out_;
  static uint64_t row_out_;
  static uint64_t fusion_;
  static uint64_t bias_addr_;
  static uint64_t row_in_;
  static uint64_t tbd_div_sh_;
  static uint64_t tbd_bank_offset_;
  static uint64_t wgt_addr_;

  static const nipe::npuv2::ConvCfg0InstData *s_inst_data_;
};  // class ConvCfg0InstRunner

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
