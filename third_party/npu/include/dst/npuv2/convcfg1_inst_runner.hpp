#pragma once

#include "dst/npuv2/npuv2_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class ConvCfg1InstRunner final : public Npuv2InstRunner {
 public:
  ConvCfg1InstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~ConvCfg1InstRunner() = default;

  static unique_ptr<ConvCfg1InstRunner> create(BankManager *bm,
                                               const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;
  void updateStaticMembers() const;

 public:
  static uint64_t opcode_;
  static uint64_t optype_;
  static uint64_t cfg_type_;
  static uint64_t win_cub_len_;
  static uint64_t gid_wgt1_;
  static uint64_t gid_wgt0_;
  static uint64_t gid_out_;
  static uint64_t gid_in_;
  static uint64_t dilation_w_;
  static uint64_t dilation_h_;
  static uint64_t stride_w_;
  static uint64_t stride_h_;
  static uint64_t kernel_w_;
  static uint64_t kernel_h_;
  static uint64_t uint8_in_;
  static uint64_t uint8_out_;
  static uint64_t group_conv_type_;

  static const nipe::npuv2::ConvCfg1InstData *s_inst_data_;
};  // class ConvCfg1InstRunner

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
