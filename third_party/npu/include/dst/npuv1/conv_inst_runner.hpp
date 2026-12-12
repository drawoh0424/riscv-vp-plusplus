#pragma once

#include "dst/npuv1/npuv1_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class ConvInstRunner final : public Npuv1InstRunner {
 public:
  ConvInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~ConvInstRunner() = default;

  static unique_ptr<ConvInstRunner> create(BankManager *bm,
                                           const nipe::InstData *inst_data);
  ProfData profile() const override;

 protected:
  void innerRun(const RunParam &run_param) override;

 private:
  vector<int8_t> readWgtData() const;
  vector<int8_t> readImgData() const;
  vector<int16_t> readBiasData() const;
  vector<int8_t> readBiasOffsetData() const;
  vector<int8_t> readOutOffsetData() const;

  vector<int64_t> conv(const vector<int8_t> &wgt_data,
                       const vector<int8_t> &in_fmp_data) const;
  void addBias(vector<int64_t> &conv_out_data) const;
  void applyNonlinear(vector<int64_t> &conv_out_data) const;
  void applyShiftCut(vector<int64_t> &conv_out_data) const;
  vector<uint8_t> applyClip(vector<int64_t> &conv_out_data) const;

  void save(const vector<uint8_t> &out_fmp_data);
  void saveForUpsampling(const vector<uint8_t> &out_fmp_data);
  void saveForTransposeConv(const vector<uint8_t> &out_fmp_data);
  void saveForDepthwiseConv(const vector<uint8_t> &out_fmp_data);

 private:
  int64_t opcode_;
  int64_t wait_;
  int64_t release_;
  int64_t bank_addr_in_;
  int64_t pad_left_;
  int64_t pad_top_;

  int64_t pad_right_;
  int64_t pad_bottom_;
  int64_t bank_id_out_;
  int64_t row_offset_;
  int64_t reserved1_;

  int64_t bank_addr_weight_;
  int64_t bank_addr_out_;
  int64_t bank_addr_offset_;

  int hw_icp_;
  int hw_ocp_;
  int hw_pp_;
};  // class ConvInstRunner

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
