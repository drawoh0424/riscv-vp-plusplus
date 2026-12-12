#pragma once

#include "dst/npuv2/npuv2_inst_runner.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class LoadInstRunner final : public Npuv2InstRunner {
 public:
  enum class LoadType {
    NORMAL = 0,
    ZERO_FILL,
    ZERO_EXPAND,
    NEARST_UPSAMPLE,
    CHANNEL_AUGMENT,
    TRANSPOSE_ACC,
    LOAD_TYPE_COUNT,
  };

 public:
  LoadInstRunner(BankManager *bm, const nipe::InstData *inst_data);
  ~LoadInstRunner() = default;

  static unique_ptr<LoadInstRunner> create(BankManager *bm,
                                           const nipe::InstData *inst_data);
  ProfData profile() const override;

 private:
  void innerRun(const RunParam &run_param) override;

  void Int8ScaleToInt8(int8_t *data, int size) const;
  void Int8ScaleToUint8(int8_t *data, int size) const;
  void Uint8ScaleToInt8(uint8_t *data, int size) const;
  void Uint8ScaleToUint8(uint8_t *data, int size) const;
  void quantize(std::vector<uint8_t> &data);
  std::vector<uint8_t> readDdrData(const RunParam &run_param);

  void transposeProcess(const std::vector<uint8_t> &data);
  void chAugmentProcess(const std::vector<uint8_t> &ddr_data);
  void normalProcess(const std::vector<uint8_t> &data);
  void zeroFillProcess(const std::vector<uint8_t> &data);
  void zeroExpAndUpSampleProcess(const std::vector<uint8_t> &data);

 private:
  uint64_t opcode_;
  uint64_t optype_;
  uint64_t wait_;
  uint64_t release_;
  uint64_t loc_gid_;
  uint64_t loc_bid_;
  uint64_t loc_baddr_;
  uint64_t glb_addr_;
};  // class LoadInstRunner

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
