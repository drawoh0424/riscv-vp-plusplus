#pragma once

#include "dst/npuv1/eleinit_inst_runner.hpp"
#include "dst/npuv1/npuv1_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class EleInstRunner final : public Npuv1InstRunner {
 public:
  EleInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~EleInstRunner() = default;

  static unique_ptr<EleInstRunner> create(BankManager *bm,
                                          const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;

  void eleAdd(const vector<int8_t> &in0, const vector<int8_t> &in1,
              vector<int8_t> &out);
  void eleMul(const vector<int8_t> &in0, const vector<int8_t> &in1,
              vector<int8_t> &out);

  template <typename T0, typename T1, typename TOUT>
  void eleAdd(const T0 *in0, const T1 *in1, TOUT *out, int size) {
    int scale_a = EleInitInstRunner::scale_a_;
    int scale_b = EleInitInstRunner::scale_b_;

    for (auto i = 0; i < size; i++) {
      int tmp0 = static_cast<int>(in0[i]);
      int tmp1 = static_cast<int>(in1[i]);

      int tmp = tmp0 * scale_a + tmp1 * scale_b;

      auto tmp_out = roundShiftCut(tmp, EleInitInstRunner::shift_cut_);

      if (EleInitInstRunner::is_out_uint8_) {
        out[i] = clipToUint8(tmp_out);
      } else {
        out[i] = clipToInt8(tmp_out);
      }
    }
  }

  template <typename T0, typename T1, typename TOUT>
  void eleMul(const T0 *in0, const T1 *in1, TOUT *out, int size) {
    for (auto i = 0; i < size; i++) {
      auto tmp = static_cast<int>(in0[i]) * static_cast<int>(in1[i]);
      auto tmp_out = roundShiftCut(tmp, EleInitInstRunner::shift_cut_);

      if (EleInitInstRunner::is_out_uint8_) {
        out[i] = clipToUint8(tmp_out);
      } else {
        out[i] = clipToInt8(tmp_out);
      }
    }
  }

 private:
  uint64_t opcode_;
  uint64_t wait_;
  uint64_t release_;
  uint64_t bank_addr_in_a_;

  uint64_t bank_addr_in_b_;
  uint64_t bank_addr_out_;
};  // class EleInstRunner

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
