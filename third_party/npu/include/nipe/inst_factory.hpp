#pragma once

#include "inst_data.hpp"
#include "inst_table.hpp"

namespace cps {
namespace nipe {

class InstFactory {
 public:
  typedef std::function<unique_ptr<InstData>()> inst_creator_t;

 public:
  virtual ~InstFactory() = default;
  const InstTable *getInstTable() const { return InstTable_; }

 public:
  bool registerInstCreatorByInstType(int inst_type,
                                     inst_creator_t inst_creator);
  bool registerInstCreatorByInstName(const string &inst_name,
                                     inst_creator_t inst_creator);

 public:
  unique_ptr<InstData> createInstByInstType(int inst_type) const;
  unique_ptr<InstData> createInstByInstName(const string &inst_name) const;

 protected:
  InstFactory(const InstTable *inst_table);

 protected:
  std::unordered_map<uint64_t, inst_creator_t> inst_type2creator_map_;

  const InstTable *InstTable_;
};  // class InstFactory

}  // namespace nipe
}  // namespace cps
