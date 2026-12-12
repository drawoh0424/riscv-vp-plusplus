#pragma once

#include "dst/npuv1/npuv1_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class PoolInstRunner final : public Npuv1InstRunner {
 public:
  PoolInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~PoolInstRunner() = default;

  static unique_ptr<PoolInstRunner> create(BankManager *bm,
                                           const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;

  vector<int> readInput();

  vector<int> maxPool(const int *in, int size);
  vector<int> avgPool(const int *in, int size);
  void shiftAndAverage(vector<int> &kernel_sum);

  vector<int8_t> clipTo8bit(const vector<int> &in);

  void writeOutput(const vector<int8_t> &out);

 private:
  uint64_t opcode_;
  uint64_t wait_;
  uint64_t release_;
  uint64_t bank_id_in_;
  uint64_t bank_id_out_;
  uint64_t pad_left_;
  uint64_t pad_top_;
  uint64_t pad_right_;
  uint64_t pad_bottom_;

  uint64_t bank_addr_in_;
  uint64_t bank_addr_out_;

  int hw_icp_;
};  // class PoolInstRunner

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
