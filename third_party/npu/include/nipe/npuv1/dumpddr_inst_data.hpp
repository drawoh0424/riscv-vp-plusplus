#pragma once
// clang-format off
#include "nipe/npuv1/npuv1_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv1 {

class DumpDdrInstData final : public Npuv1InstData {
public:
  static unique_ptr<DumpDdrInstData> create();
  unique_ptr<DumpDdrInstData> clone() const;

public:
  DumpDdrInstData();
  ~DumpDdrInstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getWait() const override;
  bool isWaitMisc() const;
  bool isWaitConv() const;
  bool isWaitSave() const;
  bool isWaitLoad() const;
  pair<int64_t, int64_t> getWaitRange() const;
  DumpDdrInstData *setWait(const string &str_val);
  DumpDdrInstData *setWait(int64_t val) override;
  DumpDdrInstData *setWaitMisc();
  DumpDdrInstData *setWaitConv();
  DumpDdrInstData *setWaitSave();
  DumpDdrInstData *setWaitLoad();
  int getWaitFieldLen() const;
  int64_t getRelease() const override;
  bool isReleaseMisc() const;
  bool isReleaseConv() const;
  bool isReleaseSave() const;
  bool isReleaseLoad() const;
  pair<int64_t, int64_t> getReleaseRange() const;
  DumpDdrInstData *setRelease(const string &str_val);
  DumpDdrInstData *setRelease(int64_t val) override;
  DumpDdrInstData *setReleaseMisc();
  DumpDdrInstData *setReleaseConv();
  DumpDdrInstData *setReleaseSave();
  DumpDdrInstData *setReleaseLoad();
  int getReleaseFieldLen() const;
  int64_t getOptype() const;
  int64_t getFileType() const;
  pair<int64_t, int64_t> getFileTypeRange() const;
  DumpDdrInstData *setFileType(int64_t val);
  int getFileTypeFieldLen() const;
  int64_t getSaveMode() const;
  pair<int64_t, int64_t> getSaveModeRange() const;
  DumpDdrInstData *setSaveMode(int64_t val);
  int getSaveModeFieldLen() const;
  int64_t getHexAddrWidth() const;
  pair<int64_t, int64_t> getHexAddrWidthRange() const;
  DumpDdrInstData *setHexAddrWidth(int64_t val);
  int getHexAddrWidthFieldLen() const;
  int64_t getHexLineSize() const;
  pair<int64_t, int64_t> getHexLineSizeRange() const;
  DumpDdrInstData *setHexLineSize(int64_t val);
  int getHexLineSizeFieldLen() const;
  int64_t getNameSize() const;
  pair<int64_t, int64_t> getNameSizeRange() const;
  DumpDdrInstData *setNameSize(int64_t val);
  int getNameSizeFieldLen() const;
  int64_t getNameAddr() const;
  pair<int64_t, int64_t> getNameAddrRange() const;
  DumpDdrInstData *setNameAddr(int64_t val);
  int getNameAddrFieldLen() const;
  int64_t getGlbAddr() const;
  pair<int64_t, int64_t> getGlbAddrRange() const;
  DumpDdrInstData *setGlbAddr(int64_t val);
  int getGlbAddrFieldLen() const;
  int64_t getTotalSize() const;
  pair<int64_t, int64_t> getTotalSizeRange() const;
  DumpDdrInstData *setTotalSize(int64_t val);
  int getTotalSizeFieldLen() const;
  int64_t getLineSize() const;
  pair<int64_t, int64_t> getLineSizeRange() const;
  DumpDdrInstData *setLineSize(int64_t val);
  int getLineSizeFieldLen() const;
  int64_t getGlbAddrBase() const;
  pair<int64_t, int64_t> getGlbAddrBaseRange() const;
  DumpDdrInstData *setGlbAddrBase(int64_t val);
  int getGlbAddrBaseFieldLen() const;
  int64_t getGlbStep() const;
  pair<int64_t, int64_t> getGlbStepRange() const;
  DumpDdrInstData *setGlbStep(int64_t val);
  int getGlbStepFieldLen() const;

}; // class DumpDdrInstData


} // namespace npuv1
} // namespace nipe
} // namespace cps
// clang-format on
