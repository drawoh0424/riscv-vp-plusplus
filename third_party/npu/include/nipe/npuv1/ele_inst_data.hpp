#pragma once
// clang-format off
#include "nipe/npuv1/npuv1_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class EleInstData final : public Npuv1InstData {
public:
  static unique_ptr<EleInstData> create();
  unique_ptr<EleInstData> clone() const;

public:
  EleInstData();
  ~EleInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getWait() const override;
  bool isWaitConv() const;
  bool isWaitSave() const;
  bool isWaitLoad() const;
  bool isWaitSystem() const;
  pair<int64_t, int64_t> getWaitRange() const;
  EleInstData *setWait(const string &str_val);
  EleInstData *setWait(int64_t val) override;
  EleInstData *setWaitConv();
  EleInstData *setWaitSave();
  EleInstData *setWaitLoad();
  EleInstData *setWaitSystem();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseConv() const;
  bool isReleaseSave() const;
  bool isReleaseLoad() const;
  bool isReleaseSystem() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  EleInstData *setRelease(const string &str_val);
  EleInstData *setRelease(int64_t val) override;
  EleInstData *setReleaseConv();
  EleInstData *setReleaseSave();
  EleInstData *setReleaseLoad();
  EleInstData *setReleaseSystem();
  int getReleaseFieldLen() const;
  int64_t getBankAddrInA() const;
  pair<int64_t, int64_t> getBankAddrInARange() const;
  EleInstData *setBankAddrInA(int64_t val);
  int getBankAddrInAFieldLen() const;
  int64_t getBankAddrInB() const;
  pair<int64_t, int64_t> getBankAddrInBRange() const;
  EleInstData *setBankAddrInB(int64_t val);
  int getBankAddrInBFieldLen() const;
  int64_t getBankAddrOut() const;
  pair<int64_t, int64_t> getBankAddrOutRange() const;
  EleInstData *setBankAddrOut(int64_t val);
  int getBankAddrOutFieldLen() const;

}; // class EleInstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
