#pragma once

#include "std.hpp"

namespace cps {

void *alignMalloc(uint64_t size, uint64_t alignment = 16);
void alignFree(void *ptr);

}  // namespace cps
