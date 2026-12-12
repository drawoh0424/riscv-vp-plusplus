#pragma once

#include "dst/npuv1/npuv1_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class DwInstRunner final : public Npuv1InstRunner {
 public:
  DwInstRunner(BankManager* bm, const nipe::InstData* inst_data);
  ~DwInstRunner() = default;

  static unique_ptr<DwInstRunner> create(BankManager* bm,
                                         const nipe::InstData* inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam& run_param) override;

  vector<int> readInput();
  vector<int> readWeight();
  vector<int> readBias();
  vector<int> readOutputOffset();
  vector<int> readBiasOffset();
  vector<int64_t> dwconv(const vector<int>& input, const vector<int>& weight);
  void addBias(vector<int64_t>& dw_out_data);
  void applyNonlinear(vector<int64_t>& dw_out_data);
  vector<int8_t> shiftOutputAndClip(vector<int64_t>& dw_out_data);
  void writeOutput(const vector<int8_t>& output);

 private:
  uint64_t opcode_;
  uint64_t wait_;
  uint64_t release_;
  uint64_t bank_addr_in_;
  uint64_t pad_left_;
  uint64_t pad_top_;

  uint64_t pad_right_;
  uint64_t pad_bottom_;

  uint64_t bank_addr_weight_;
  uint64_t bank_addr_out_;
  uint64_t bank_addr_offset_;

  int hw_icp_;
  int hw_ocp_;
  int hw_pp_;
};  // class DwInstRunner

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
