#pragma once

#include "dst/npuv2/npuv2_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class ConvCfg2InstRunner final : public Npuv2InstRunner {
 public:
  ConvCfg2InstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~ConvCfg2InstRunner() = default;

  static unique_ptr<ConvCfg2InstRunner> create(BankManager *bm,
                                               const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;
  void updateStaticMembers() const;

 public:
  static uint64_t opcode_;
  static uint64_t optype_;
  static uint64_t cfg_type_;
  static uint64_t ic_;
  static uint64_t oc_;
  static uint64_t fmp_w_;
  static uint64_t in_addr_jump_;
  static uint64_t out_addr_jump_;

  static const nipe::npuv2::ConvCfg2InstData *s_inst_data_;
};  // class ConvCfg2InstRunner

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
