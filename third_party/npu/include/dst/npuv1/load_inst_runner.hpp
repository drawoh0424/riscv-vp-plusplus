#pragma once

#include "dst/npuv1/npuv1_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class LoadInstRunner final : public Npuv1InstRunner {
 public:
  enum class DataCategory {
    IO = 0,
    WEIGHT,
    BIAS_OFFSET,
    DATA_CATEGORY_COUNT,
  };  // enum class DataCategory

 public:
  LoadInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~LoadInstRunner() = default;

  static unique_ptr<LoadInstRunner> create(BankManager *bm,
                                           const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;

 private:
  void writeBankLineAlign(const void *data, Bank *bank_obj);

 private:
  uint64_t opcode_;
  uint64_t wait_;
  uint64_t release_;
  uint64_t iwb_id_;
  uint64_t bank_id_;
  uint64_t bank_addr_;

  uint64_t line_size_;
  uint64_t total_size_;
  uint64_t zero_fill_;

  uint64_t ddr_addr_;
};  // class LoadInstRunner

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
