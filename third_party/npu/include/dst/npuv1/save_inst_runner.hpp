#pragma once

#include "dst/npuv1/npuv1_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class SaveInstRunner final : public Npuv1InstRunner {
 public:
  SaveInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~SaveInstRunner() = default;

  static unique_ptr<SaveInstRunner> create(BankManager *bm,
                                           const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;

  void readBankImg(void *buff, Bank *bank_obj) const;
  void postProcessInt8ClipInt8(int8_t *data, int size) const;
  void postProcessInt8ClipUint8(int8_t *data, int size) const;
  void postProcessUint8ClipInt8(uint8_t *data, int size) const;
  void postProcessUint8ClipUint8(uint8_t *data, int size) const;

 private:
  uint64_t opcode_;
  uint64_t wait_;
  uint64_t release_;
  uint64_t iwb_id_;
  uint64_t bank_id_;
  uint64_t bank_addr_;

  uint64_t total_size_;
  uint64_t bank_step_;
  uint64_t bank_offset_;

  uint64_t line_size_;
  uint64_t scale_;
  uint64_t shift_cut_;
  uint64_t is_in_uint8_;
  uint64_t is_out_uint8_;

  uint64_t ddr_step_;

  uint64_t ddr_addr_;
};  // class SaveInstRunner

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
