#pragma once
// clang-format off
#include "nipe/npuv1/npuv1_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class SystemInstData final : public Npuv1InstData {
public:
  static unique_ptr<SystemInstData> create();
  unique_ptr<SystemInstData> clone() const;

public:
  SystemInstData();
  ~SystemInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getWait() const override;
  bool isWaitMisc() const;
  bool isWaitConv() const;
  bool isWaitSave() const;
  bool isWaitLoad() const;
  pair<int64_t, int64_t> getWaitRange() const;
  SystemInstData *setWait(const string &str_val);
  SystemInstData *setWait(int64_t val) override;
  SystemInstData *setWaitMisc();
  SystemInstData *setWaitConv();
  SystemInstData *setWaitSave();
  SystemInstData *setWaitLoad();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseMisc() const;
  bool isReleaseConv() const;
  bool isReleaseSave() const;
  bool isReleaseLoad() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  SystemInstData *setRelease(const string &str_val);
  SystemInstData *setRelease(int64_t val) override;
  SystemInstData *setReleaseMisc();
  SystemInstData *setReleaseConv();
  SystemInstData *setReleaseSave();
  SystemInstData *setReleaseLoad();
  int getReleaseFieldLen() const;
  int64_t getFunc() const;
  pair<int64_t, int64_t> getFuncRange() const;
  SystemInstData *setFunc(int64_t val);
  int getFuncFieldLen() const;

}; // class SystemInstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
