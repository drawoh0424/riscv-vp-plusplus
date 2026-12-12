#pragma once

#include <condition_variable>
#include <mutex>

namespace cps {
namespace dst {

class Semaphore {
 public:
  Semaphore(long count = 0) : count_(count) {}
  Semaphore(const Semaphore &) = delete;
  ~Semaphore() {}

  void signal() {
    std::unique_lock<std::mutex> lock(mtx_);
    if (++count_ <= 0) {
      cv_.notify_one();
    }
  }

  void wait() {
    std::unique_lock<std::mutex> lock(mtx_);
    if (--count_ < 0) {
      cv_.wait(lock);
    }
  }

 private:
  long count_;
  std::mutex mtx_;
  std::condition_variable cv_;
};  // class Semaphore

}  // namespace dst
}  // namespace cps
