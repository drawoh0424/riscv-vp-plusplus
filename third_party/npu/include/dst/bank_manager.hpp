#pragma once

#include "dst/bank.hpp"
#include "dst/npu_config.hpp"

namespace cps {
namespace dst {

class BankManager {
 public:
  explicit BankManager(const NpuConfig *npu_cfg);
  virtual ~BankManager() = default;

  const NpuConfig *npuConfig() const { return npu_cfg_; };

  virtual Bank *bank(int bank_id) const = 0;
  virtual Bank *bank(int bank_group_id, int bank_id) const = 0;

  int bankCount() const { return banks_.size(); }
  void read(void *buf, int bank_id, int line_index, int size) const;
  vector<uint8_t> read(int bank_id, int line_index, int size) const;
  void write(const void *data, int bank_id, int line_index, int size);
  void saveHex(const string &filename,
               int addr_width = Bank::HEX_DEFAULT_ADDR_WIDTH,
               int bank_id_width = Bank::HEX_DEFAULT_ID_WIDTH) const;
  void loadHex(const string &filename);

 public:
  struct BankGroup {
    int bank_index_base;
    int bank_count;
  };
  virtual const BankGroup &getBankGroupInfo(int group_id) const = 0;

  virtual int icp() const = 0;
  virtual int pp() const = 0;
  virtual int ocp() const = 0;

 protected:
  void parseHexStream(std::istream &is);

 protected:
  const NpuConfig *npu_cfg_;
  std::map<int, BankGroup> bank_group_map_;
  std::vector<std::unique_ptr<Bank>> banks_;
};  // class BankManager

}  // namespace dst
}  // namespace cps
