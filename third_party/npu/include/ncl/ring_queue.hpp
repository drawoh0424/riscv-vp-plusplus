

#pragma once

#include "std.hpp"

namespace cps {

// A thread safe queue with a size limit.
// When it is full, it will overwrite the earliest element.
template <typename T>
class RingQueue {
 public:
  explicit RingQueue(size_t capacity)
      : capacity_(capacity), buffer_(capacity), front_(0U), rear_(0U) {}

  // four simple funcs to lookup ring's status.
  size_t capacity() const { return capacity_; }
  size_t size() const { return (capacity_ + rear_ - front_) % capacity_; }
  bool empty() const { return front_ == rear_; }
  bool full() const { return front_ == ((rear_ + 1) % capacity_); }

  // Copy the value to the end of this queue.
  void push(const T& value) {
    std::unique_lock<mutex> lk(mtx_);
    cv_producer_.wait(lk, [this] { return !full(); });

    buffer_[rear_] = value;
    rear_ = (rear_ + 1) % capacity_;
    lk.unlock();

    cv_consumer_.notify_one();
  }

  // Copy the value to the end of this queue.
  void push(T&& value) {
    std::unique_lock<mutex> lk(mtx_);
    cv_producer_.wait(lk, [this] { return !full(); });

    buffer_[rear_] = move(value);
    rear_ = (rear_ + 1) % capacity_;
    lk.unlock();

    cv_consumer_.notify_one();
  }

  // pop the top element of the queue
  T pop() {
    std::unique_lock<mutex> lk(mtx_);
    cv_consumer_.wait(lk, [this] { return !empty(); });

    auto res = move(buffer_[front_]);
    front_ = (front_ + 1) % capacity_;
    lk.unlock();

    cv_producer_.notify_one();
    return res;
  }

  // pop the top element of the queue
  bool pop(int64_t time_out, T& data) {
    std::unique_lock<mutex> lk(mtx_);
    if (!cv_consumer_.wait_for(lk, std::chrono::milliseconds(time_out),
                               [this] { return !empty(); })) {
      return false;
    }

    data = move(buffer_[front_]);
    front_ = (front_ + 1) % capacity_;
    lk.unlock();

    cv_producer_.notify_one();
    return true;
  }

 private:
  size_t capacity_;
  vector<T> buffer_;
  size_t front_;
  size_t rear_;

  mutex mtx_;
  std::condition_variable cv_consumer_;
  std::condition_variable cv_producer_;
};

}  // namespace cps
