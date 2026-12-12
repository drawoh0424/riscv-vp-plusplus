#pragma once

#include "dst/basis.hpp"

namespace cps {
namespace dst {

enum class SimSpaceType { io, wgt, inst, prof, dbg, num };

struct MetaSpace {
  int64_t addr;
  int64_t size;
};

class SimSpace {
 public:
  explicit SimSpace();
  ~SimSpace() = default;

  void set(SimSpaceType type, int64_t addr, int64_t size);
  MetaSpace get(SimSpaceType type) const;
  int64_t getAddr(SimSpaceType type) const;
  int64_t getSize(SimSpaceType type) const;

  bool check() const;

 private:
  std::array<MetaSpace, E2I(SimSpaceType::num)> mem_;
};

}  // namespace dst
}  // namespace cps
