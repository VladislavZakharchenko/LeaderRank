
inline bool comparator_vertex_value(const std::pair<int, float>& a,
                                    const std::pair<int, float>& b) {
  return a.second > b.second;
}

template <typename T>
class BinaryWriter {
 public:
  BinaryWriter(std::size_t buff_size) {
    buff_size_ = buff_size;
    buff_.reserve(buff_size_);
  }
  BinaryWriter(const std::string& filename, std::size_t buff_size) {
    filename_ = filename;
    buff_size_ = buff_size;
    buff_.reserve(buff_size_);
  }
  void write(T value) {
    buff_.emplace_back(value);
    if (buff_.size() == buff_size_) {
      fwrite(buff_.data(), sizeof(T), buff_.size(), file_);
      buff_.clear();
    }
  }
  void Open(const std::string& filename) {
    filename_ = filename;
    close = false;
    file_ = fopen(filename_.c_str(), "wb");
  }
  void Open() {
    close = false;
    file_ = fopen(filename_.c_str(), "wb");
  }
  void Close() {
    fwrite(buff_.data(), sizeof(T), buff_.size(), file_);
    buff_.clear();
    fclose(file_);
    close = true;
  }
  ~BinaryWriter() {
    if (!close) {
      fwrite(buff_.data(), sizeof(T), buff_.size(), file_);
      fclose(file_);
    }
  }

 private:
  std::vector<T> buff_;
  size_t buff_size_;
  FILE* file_;
  std::string filename_;
  bool close = true;
};