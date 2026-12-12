#pragma once

#include "dst/bank_manager.hpp"

namespace cps {
namespace dst {
namespace npuv1 {

class Npuv1BankManager final : public BankManager {
 public:
  enum class BankLogicGroupEnum {
    IO = 0,
    IO_LOAD,
    IO_SAVE,
    WEIGHT,
    BIAS_OFFSET,
    BANK_LOGIC_GROUP_COUNT,
  };  // enum class BankLogicGroupEnum

  static unique_ptr<Npuv1BankManager> create();

 public:
  explicit Npuv1BankManager();

  Bank *bank(int bank_id) const override;
  Bank *bank(int bank_group_id, int bank_id) const override;
  int icp() const override;
  int pp() const override;
  int ocp() const override;

  const BankGroup &getBankGroupInfo(int group_id) const override;
};  // class Npuv1BankManager

}  // namespace npuv1
}  // namespace dst
}  // namespace cps
