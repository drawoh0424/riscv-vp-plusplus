#pragma once

#include "dst/npuv1/npuv1_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class ActvInstRunner final : public Npuv1InstRunner {
 public:
  ActvInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~ActvInstRunner() = default;

  static unique_ptr<ActvInstRunner> create(BankManager *bm,
                                           const nipe::InstData *inst_data);
  static int64_t doRelu(int64_t data);
  static int64_t doLeakyRelu01(int64_t data);
  static int64_t doLeakyRelu001(int64_t data);

  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;

 private:
  uint64_t opcode_;
  uint64_t wait_;
  uint64_t release_;
  uint64_t bank_addr_in_;

  uint64_t bank_addr_out_;
};  // class ActvInstRunner

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
