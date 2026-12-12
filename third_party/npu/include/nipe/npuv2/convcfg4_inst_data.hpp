#pragma once
// clang-format off
#include "nipe/npuv2/npuv2_inst_data.hpp"

namespace cps {
namespace nipe {
namespace npuv2 {

class ConvCfg4InstData final : public Npuv2InstData {
public:
  static unique_ptr<ConvCfg4InstData> create();
  unique_ptr<ConvCfg4InstData> clone() const;

public:
  ConvCfg4InstData();
  ~ConvCfg4InstData() = default;

public:
  int64_t getOpcode() const;
  int64_t getOptype() const;
  int64_t getCfgType() const;
  int64_t getPermCode15() const;
  pair<int64_t, int64_t> getPermCode15Range() const;
  ConvCfg4InstData *setPermCode15(int64_t val);
  int getPermCode15FieldLen() const;
  int64_t getPermCode14() const;
  pair<int64_t, int64_t> getPermCode14Range() const;
  ConvCfg4InstData *setPermCode14(int64_t val);
  int getPermCode14FieldLen() const;
  int64_t getPermCode13() const;
  pair<int64_t, int64_t> getPermCode13Range() const;
  ConvCfg4InstData *setPermCode13(int64_t val);
  int getPermCode13FieldLen() const;
  int64_t getPermCode12() const;
  pair<int64_t, int64_t> getPermCode12Range() const;
  ConvCfg4InstData *setPermCode12(int64_t val);
  int getPermCode12FieldLen() const;
  int64_t getPermCode11() const;
  pair<int64_t, int64_t> getPermCode11Range() const;
  ConvCfg4InstData *setPermCode11(int64_t val);
  int getPermCode11FieldLen() const;
  int64_t getPermCode10() const;
  pair<int64_t, int64_t> getPermCode10Range() const;
  ConvCfg4InstData *setPermCode10(int64_t val);
  int getPermCode10FieldLen() const;
  int64_t getPermCode9() const;
  pair<int64_t, int64_t> getPermCode9Range() const;
  ConvCfg4InstData *setPermCode9(int64_t val);
  int getPermCode9FieldLen() const;
  int64_t getPermCode8() const;
  pair<int64_t, int64_t> getPermCode8Range() const;
  ConvCfg4InstData *setPermCode8(int64_t val);
  int getPermCode8FieldLen() const;
  int64_t getPermCode7() const;
  pair<int64_t, int64_t> getPermCode7Range() const;
  ConvCfg4InstData *setPermCode7(int64_t val);
  int getPermCode7FieldLen() const;
  int64_t getPermCode6() const;
  pair<int64_t, int64_t> getPermCode6Range() const;
  ConvCfg4InstData *setPermCode6(int64_t val);
  int getPermCode6FieldLen() const;
  int64_t getPermCode5() const;
  pair<int64_t, int64_t> getPermCode5Range() const;
  ConvCfg4InstData *setPermCode5(int64_t val);
  int getPermCode5FieldLen() const;
  int64_t getPermCode4() const;
  pair<int64_t, int64_t> getPermCode4Range() const;
  ConvCfg4InstData *setPermCode4(int64_t val);
  int getPermCode4FieldLen() const;
  int64_t getPermCode3() const;
  pair<int64_t, int64_t> getPermCode3Range() const;
  ConvCfg4InstData *setPermCode3(int64_t val);
  int getPermCode3FieldLen() const;
  int64_t getPermCode2() const;
  pair<int64_t, int64_t> getPermCode2Range() const;
  ConvCfg4InstData *setPermCode2(int64_t val);
  int getPermCode2FieldLen() const;
  int64_t getPermCode1() const;
  pair<int64_t, int64_t> getPermCode1Range() const;
  ConvCfg4InstData *setPermCode1(int64_t val);
  int getPermCode1FieldLen() const;
  int64_t getPermCode0() const;
  pair<int64_t, int64_t> getPermCode0Range() const;
  ConvCfg4InstData *setPermCode0(int64_t val);
  int getPermCode0FieldLen() const;

}; // class ConvCfg4InstData


} // namespace npuv2
} // namespace nipe
} // namespace cps
// clang-format on
