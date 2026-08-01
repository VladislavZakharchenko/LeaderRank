#include "Reader.h"
#include "Writer.h"

template <typename T, typename Comparator = std::less<T>>
void merge(BinaryReader<T>& left, BinaryReader<T>& right, BinaryWriter<T>& res,
           Comparator comparator) {
  std::optional<T> value_left;
  std::optional<T> value_right;
  value_left = left.read();
  value_right = right.read();
  while (value_left.has_value() && value_right.has_value()) {
    if (comparator(value_left.value(), value_right.value())) {
      res.write(value_left.value());
      value_left = left.read();
    } else {
      res.write(value_right.value());
      value_right = right.read();
    }
  }
  while (value_left.has_value()) {
    res.write(value_left.value());
    value_left = left.read();
  }
  while (value_right.has_value()) {
    res.write(value_right.value());
    value_right = right.read();
  }
}

template <typename T, typename Comparator = std::less<T>>
void bsort(const std::string& filename_input,
           const std::string& filename_output, const std::string& directory,
           Comparator comparator, const size_t B = (1 << 21)) {
  std::vector<T> buff(B);
  std::vector<std::string> position;
  size_t num = 0;
  FILE* data = fopen(filename_input.c_str(), "rb");
  while (true) {
    size_t sz = fread(buff.data(), sizeof(T), B, data);
    if (sz == 0) {
      break;
    }
    std::sort(buff.begin(), buff.begin() + sz, comparator);
    std::string pos = directory + std::to_string(num++) + ".bin";
    FILE* cur = fopen(pos.c_str(), "wb");
    fwrite(buff.data(), sizeof(T), sz, cur);
    fclose(cur);
    position.emplace_back(pos);
  }
  fclose(data);
  while (position.size() > 1) {
    std::vector<std::string> next_position;
    for (int i = 0; i < position.size(); i += 2) {
      if (i + 1 == position.size()) {
        next_position.emplace_back(position[i]);
        break;
      }
      std::string left = position[i];
      std::string right = position[i + 1];
      std::string res = directory + std::to_string(num++) + ".bin";
      next_position.emplace_back(res);
      {
        BinaryReader<T> left_(left.c_str(), B);
        BinaryReader<T> right_(right.c_str(), B);
        BinaryWriter<T> res_(res.c_str(), B);
        left_.Open();
        right_.Open();
        res_.Open();
        merge<T>(left_, right_, res_, comparator);
      }
      std::remove(left.c_str());
      std::remove(right.c_str());
    }
    std::swap(position, next_position);
  }
  std::remove(filename_output.c_str());
  std::rename(position[0].c_str(), filename_output.c_str());
  std::remove(position[0].c_str());
}

void merge_edge(BinaryReader<std::pair<float, int>>& left,
                BinaryReader<std::pair<float, int>>& right,
                BinaryWriter<std::pair<float, int>>& res) {
  std::optional<std::pair<float, int>> value_left;
  std::optional<std::pair<float, int>> value_right;
  value_left = left.read();
  value_right = right.read();
  while (value_left.has_value() && value_right.has_value()) {
    if (value_left.value().second < value_right.value().second) {
      res.write(value_left.value());
      value_left = left.read();
    } else {
      res.write(value_right.value());
      value_right = right.read();
    }
  }
  while (value_left.has_value()) {
    res.write(value_left.value());
    value_left = left.read();
  }
  while (value_right.has_value()) {
    res.write(value_right.value());
    value_right = right.read();
  }
}

void bsort_edge(const std::string& filename_input,
                const std::string& filename_output,
                const std::string& directory, const size_t B = (1 << 22)) {
  static std::vector<std::pair<float, int>> buff;
  buff.resize(B);
  static BinaryReader<std::pair<float, int>> left_(B);
  static BinaryReader<std::pair<float, int>> right_(B);
  static BinaryWriter<std::pair<float, int>> res_(B);
  std::vector<std::string> position;
  size_t num = 0;
  FILE* data = fopen(filename_input.c_str(), "rb");
  while (true) {
    size_t sz = fread(buff.data(), sizeof(std::pair<float, int>), B, data);
    if (sz == 0) {
      break;
    }
    std::sort(
        buff.begin(), buff.begin() + sz,
        [&](const std::pair<float, int>& a, const std::pair<float, int>& b) {
          return a.second < b.second;
        });
    std::string pos = directory + std::to_string(num++) + ".bin";
    FILE* cur = fopen(pos.c_str(), "wb");
    fwrite(buff.data(), sizeof(std::pair<float, int>), sz, cur);
    fclose(cur);
    position.emplace_back(pos);
  }
  fclose(data);

  while (position.size() > 1) {
    std::vector<std::string> next_position;
    for (int i = 0; i < position.size(); i += 2) {
      if (i + 1 == position.size()) {
        next_position.emplace_back(position[i]);
        break;
      }
      std::string left = position[i];
      std::string right = position[i + 1];
      std::string res = directory + std::to_string(num++) + ".bin";
      next_position.emplace_back(res);
      {
        left_.Open(left.c_str());
        right_.Open(right.c_str());
        res_.Open(res.c_str());
        merge_edge(left_, right_, res_);
        left_.Close();
        right_.Close();
        res_.Close();
      }
      std::remove(left.c_str());
      std::remove(right.c_str());
    }
    std::swap(position, next_position);
  }
  std::remove(filename_output.c_str());
  std::rename(position[0].c_str(), filename_output.c_str());
  std::remove(position[0].c_str());
}