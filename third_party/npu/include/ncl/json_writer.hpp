
#pragma once

#include "std.hpp"

namespace cps {

class JsonWriter {
 public:
  JsonWriter() : os_(ss_) {}

  explicit JsonWriter(std::ostream &os) : os_(os) {}

  ~JsonWriter() { os_.flush(); }

  JsonWriter &write(const char *value) {
    prefix();
    // os_ << "\"" << value << "\"";
    os_.write("\"", 1);
    os_.write(value, strlen(value));
    os_.write("\"", 1);
    return *this;
  }

  JsonWriter &write(const std::string &value) { return write(value.c_str()); }

  JsonWriter &write(bool value) {
    prefix();
    os_ << (value ? "true" : "false");
    return *this;
  }

  template <typename T>
  JsonWriter &write(T value) {
    prefix();
    os_ << value;
    return *this;
  }

  template <typename T>
  JsonWriter &write(const vector<T> &value) {
    startArray();
    for (auto i = 0u; i < value.size(); i++) {
      write(value[i]);
    }
    endArray();
    return *this;
  }

  template <typename T, typename H>
  JsonWriter &write(T key, H value) {
    write(key).write(value);
    return *this;
  }

  JsonWriter &startObject() {
    prefix();
    level_stack_.push(Level(false));
    os_ << "{";
    return *this;
  }

  JsonWriter &endObject() {
    level_stack_.pop();
    os_ << "}";
    return *this;
  }

  JsonWriter &startArray() {
    prefix();
    level_stack_.push(Level(true));
    os_ << "[";
    return *this;
  }

  JsonWriter &endArray() {
    level_stack_.pop();
    os_ << "]";
    return *this;
  }

  void flush() { os_.flush(); }

  std::string str() const {
    if (&os_ != &ss_) {
      NCL_LOGE << "Content has been exported";
    }
    return ss_.str();
  }

 protected:
  struct Level {
    Level(bool _is_in_array) : value_count(0), is_in_array(_is_in_array) {}
    size_t value_count;  //!< number of values in this level
    bool is_in_array;    //!< true if in array, otherwise in object
  };

  void prefix() {
    if (!level_stack_.empty()) {  // this value is not at root
      auto &level = level_stack_.top();
      if (level.value_count > 0) {
        if (level.is_in_array) {
          os_ << ",";  // add comma if it is not the first element in array
        } else {
          os_ << ((level.value_count % 2 == 0) ? ',' : ':');  // in object
        }
      }

      level.value_count++;
    }
  }

 protected:
  std::stack<Level> level_stack_;
  std::stringstream ss_;
  std::ostream &os_;
};  // class JsonWriter

}  // namespace cps
