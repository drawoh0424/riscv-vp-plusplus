#pragma once

#include "dst/npuv2/npuv2_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class SaveInstRunner final : public Npuv2InstRunner {
 public:
  SaveInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~SaveInstRunner() = default;

  static unique_ptr<SaveInstRunner> create(BankManager *bm,
                                           const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;

  void readDataFromBank(std::vector<uint8_t> &bank_data);
  void writeDataToDDR(std::vector<uint8_t> &bank_data,
                      const RunParam &run_param);

 private:
  uint64_t opcode_;
  uint64_t optype_;
  uint64_t wait_;
  uint64_t release_;
  uint64_t loc_gid_;
  uint64_t loc_bid_;
  uint64_t loc_baddr_;
  uint64_t glb_addr_;
};  // class SaveInstRunner

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
