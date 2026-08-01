
template <typename T>
class BinaryReader {
 public:
  BinaryReader(std::size_t buff_size) {
    ptr_ = 0;
    buff_size_ = buff_size;
    buff_.resize(buff_size_);
  }
  BinaryReader(const std::string& filename, std::size_t buff_size) {
    filename_ = filename;
    ptr_ = 0;
    buff_size_ = buff_size;
    buff_.resize(buff_size_);
  }
  std::optional<T> read() {
    if (close) {
      return std::nullopt;
    }
    if (ptr_ == cur_size_) {
      size_t sz = fread(buff_.data(), sizeof(T), buff_size_, file_);
      if (sz == 0) {
        fclose(file_);
        close = true;
        return std::nullopt;
      }
      cur_size_ = sz;
      ptr_ = 0;
    }
    return buff_[ptr_++];
  }
  void Open(const std::string& filename) {
    filename_ = filename;
    close = false;
    file_ = fopen(filename_.c_str(), "rb");
    size_t sz = fread(buff_.data(), sizeof(T), buff_size_, file_);
    ptr_ = 0;
    if (sz == 0) {
      fclose(file_);
      close = true;
    }
    cur_size_ = sz;
  }
  void Open() {
    close = false;
    file_ = fopen(filename_.c_str(), "rb");
    size_t sz = fread(buff_.data(), sizeof(T), buff_size_, file_);
    ptr_ = 0;
    if (sz == 0) {
      fclose(file_);
      close = true;
    }
    cur_size_ = sz;
  }
  void Close() {
    if (!close) {
      fclose(file_);
      close = true;
    }
  }
  ~BinaryReader() {
    if (!close) fclose(file_);
  }

 private:
  std::vector<T> buff_;
  size_t buff_size_;
  size_t cur_size_;
  size_t ptr_;
  FILE* file_;
  std::string filename_;
  bool close = true;
};

inline std::optional<std::pair<int, float>> get_vertex_value(
    BinaryReader<std::pair<float, int>>& data_,
    std::optional<std::pair<float, int>>& next_edge_) {
  if (!next_edge_.has_value()) {
    return std::nullopt;
  }
  int cur_id = next_edge_.value().second;
  float cur_rnk = 0.0;
  while (next_edge_.has_value() && next_edge_.value().second == cur_id) {
    cur_rnk += next_edge_.value().first;
    next_edge_ = data_.read();
  }
  return {{cur_id, cur_rnk}};
}
