
namespace cps {
template <typename T>
void chkOpen(T &f, const string &fname) {
  struct stat buf;

  if (lstat(fname.c_str(), &buf) == -1) {
    cerr << fname << " stat error: " << strerror(errno) << endl;
    abort();
  }

  // handle file
  if (S_ISDIR(buf.st_mode)) {
    cerr << "Not a normal file: " << fname << endl;
    abort();
  }

  if (f.fail()) {
    cerr << "open file fail(): " << fname << endl;
    abort();
  }

  if (f.bad()) {
    cerr << "open file bad(): " << fname << endl;
    abort();
  }

  if (f.eof()) {
    cerr << "open file eof(): " << fname << endl;
    abort();
  }
}

template <typename T>
uint64_t loadDec(const string &fname, T *data, uint64_t size) {
  string word;
  std::fstream f(fname);
  vector<string> ori_data;

  chkOpen(f, fname);

  uint64_t num = 0;
  while (f >> word) {
    if (num > size) {
      NCL_LOGW << "file size exceeds memory size: " << fname;
      break;
    }

    try {
      data[num++] = stoll(word, nullptr, 10);
    } catch (std::invalid_argument &e) {
      NCL_LOGE << e.what() << " invalid argument!";
      abort();
    }
  }

  return num;
}

template <typename T>
void saveDec(const string &fname, const T *data, uint64_t size, int line_size,
             SaveMode mode) {
  // write into file
  std::ofstream f;

  if (mode == SaveMode::TRUNC) {
    f.open(fname, std::ios::trunc);
  } else {
    f.open(fname, std::ios::app);
  }

  chkOpen(f, fname);

  // line related vars
  int line_num = size / line_size + 1;
  int line_left = size % line_size;

  // write line_num lines
  for (int i = 0; i < line_num; i++) {
    // handle last line, it's special
    if (i == line_num - 1 && line_left == 0) break;

    // write line_size data every line
    for (int j = 0; j < line_size; j++) {
      // handle last line, it's special
      if (i == line_num - 1 && j >= line_left) break;

      // every 4 data elements, insert 4 spaces
      if (j != 0 && j % 4 == 0)
        f << " "
          << " "
          << " "
          << " ";

      // save data using related format
      if (line_size == 1) {
        f << std::dec << +data[i * line_size + j];
      } else {
        if (sizeof(T) == 1) {
          f << std::dec << setw(6) << setfill(' ') << +data[i * line_size + j];
        } else if (sizeof(T) == 2) {
          f << std::dec << setw(9) << setfill(' ') << +data[i * line_size + j];
        } else if (sizeof(T) == 4) {
          f << std::dec << setw(12) << setfill(' ') << +data[i * line_size + j];
        } else if (sizeof(T) == 8) {
          f << std::dec << setw(24) << setfill(' ') << +data[i * line_size + j];
        } else {
          NCL_LOGE << "Not support type, sizeof(T) = " << sizeof(T) << endl;
          abort();
        }
      }
    }
    f << endl;
  }

  f.close();
}

}  // namespace cps
