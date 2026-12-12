#pragma once

#include "dst/bank_manager.hpp"

namespace cps {
namespace dst {
namespace npuv2 {

class Npuv2BankManager final : public BankManager {
 public:
  static unique_ptr<Npuv2BankManager> create();

 public:
  explicit Npuv2BankManager();

  Bank *bank(int bank_id) const override;
  Bank *bank(int bank_group_id, int bank_id) const override;
  int icp() const override;
  int pp() const override;
  int ocp() const override;

  const BankGroup &getBankGroupInfo(int group_id) const override;
};  // class Npuv2BankManager

}  // namespace npuv2
}  // namespace dst
}  // namespace cps
