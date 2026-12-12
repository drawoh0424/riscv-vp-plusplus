#pragma once

#include "dst/npuv2/npuv2_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class ConvCfg4InstRunner final : public Npuv2InstRunner {
 public:
  ConvCfg4InstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~ConvCfg4InstRunner() = default;

  static unique_ptr<ConvCfg4InstRunner> create(BankManager *bm,
                                               const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;
  void updateStaticMembers() const;

 public:
  static uint64_t opcode_;
  static uint64_t optype_;
  static uint64_t cfg_type_;
  static uint64_t perm_code_15_;
  static uint64_t perm_code_14_;
  static uint64_t perm_code_13_;
  static uint64_t perm_code_12_;
  static uint64_t perm_code_11_;
  static uint64_t perm_code_10_;
  static uint64_t perm_code_9_;
  static uint64_t perm_code_8_;
  static uint64_t perm_code_7_;
  static uint64_t perm_code_6_;
  static uint64_t perm_code_5_;
  static uint64_t perm_code_4_;
  static uint64_t perm_code_3_;
  static uint64_t perm_code_2_;
  static uint64_t perm_code_1_;
  static uint64_t perm_code_0_;

  static const nipe::npuv2::ConvCfg4InstData *s_inst_data_;
};  // class ConvCfg4InstRunner

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
