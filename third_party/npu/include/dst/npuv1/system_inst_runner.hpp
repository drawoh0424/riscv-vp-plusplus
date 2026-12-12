#pragma once

#include "dst/npuv1/npuv1_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class SystemInstRunner final : public Npuv1InstRunner {
 public:
  SystemInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~SystemInstRunner() = default;

  static unique_ptr<SystemInstRunner> create(BankManager *bm,
                                             const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;

 private:
  uint64_t opcode_;
  uint64_t wait_;
  uint64_t release_;
  uint64_t func_;
};  // class SystemInstRunner

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
