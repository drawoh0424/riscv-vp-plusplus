#pragma once

#include "dst/npuv2/npuv2_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class ConvInstRunner final : public Npuv2InstRunner {
 public:
  ConvInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~ConvInstRunner() = default;

  static unique_ptr<ConvInstRunner> create(BankManager *bm,
                                           const nipe::InstData *inst_data);
  ProfData profile() const override;

 protected:
  void innerRun(const RunParam &run_param) override;

 private:
  // data prepare
  vector<uint8_t> readFmp() const;
  vector<int8_t> readWgt() const;
  vector<int64_t> readBias() const;
  vector<uint8_t> readOffset() const;
  vector<map<uint8_t, uint8_t>> readLut() const;
  vector<int16_t> fmpInCast(const vector<uint8_t> &in_fmp_data) const;

  // conv
  vector<int64_t> ConvCompute(const vector<int8_t> &wgt_data,
                              const vector<int16_t> &in_fmp_data) const;

  // post data-process
  void nonLinearProc(vector<int64_t> &conv_out_data) const;
  void shiftCutProc(vector<int64_t> &conv_out_data) const;
  vector<uint8_t> clipProc(vector<int64_t> &conv_out_data) const;
  void actLutProc(vector<uint8_t> &conv_out_data) const;

  // save
  void save(const vector<uint8_t> &out_fmp_data);
  void normalConvSave(const vector<uint8_t> &out_fmp_data);
  void fusionConvSave(const vector<uint8_t> &out_fmp_data);

 private:
  int64_t left_border_;
  int64_t right_rem_;
  int64_t top_border_;
  int64_t bottom_border_;
  int64_t fmp_i_addr_;
  int64_t fmp_o_addr_;

  int hw_icp_;
  int hw_ocp_;
  int hw_pp_;
};  // class ConvInstRunner

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
