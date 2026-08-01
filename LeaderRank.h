#include "BSort.h"
#include "Converter.h"

inline void init_degree(const std::string& data, const std::string& degree,
                        const size_t B = (1 << 21)) {
  BinaryReader<std::array<int, 2>> data_(data.c_str(), B);
  BinaryWriter<int> deg_(degree.c_str(), B);
  data_.Open();
  deg_.Open();
  std::optional<int> prev;
  int node_deg = 1;
  std::optional<std::array<int, 2>> cur_edge;
  cur_edge = data_.read();
  while (cur_edge.has_value()) {
    if (!prev.has_value()) {
      prev = cur_edge.value()[0];
    }
    if (prev.value() != cur_edge.value()[0]) {
      deg_.write(node_deg);
      node_deg = 1;
      prev.value() = cur_edge.value()[0];
    }
    node_deg++;
    cur_edge = data_.read();
  }
  deg_.write(node_deg);
}

inline void init_data_tmp(const std::string& data, const std::string& degree,
                          const std::string& data_tmp,
                          const size_t B = (1 << 21)) {
  BinaryReader<std::array<int, 2>> data_(data, B);
  BinaryReader<int> deg_(degree, B);
  BinaryWriter<std::pair<float, int>> data_tmp_(data_tmp, B);
  data_.Open();
  deg_.Open();
  data_tmp_.Open();
  std::optional<int> prev;
  std::optional<std::array<int, 2>> cur_edge = data_.read();
  std::optional<int> node_deg;
  float value = 1.0;
  while (cur_edge.has_value()) {
    if (!prev.has_value() || prev.value() != cur_edge.value()[0]) {
      node_deg = deg_.read();
      prev = cur_edge.value()[0];
    }
    data_tmp_.write({1.0 / node_deg.value(), cur_edge.value()[1]});
    cur_edge = data_.read();
  }
}

enum {
  MAGIC_CONST = 50,
};

inline void GetLeaderRank(const std::string& input, const std::string& output,
                          const std::string& directory = "",
                          const size_t B = (1 << 21)) {
  std::string input_bin = directory + "input.bin";
  std::string data_less = directory + "data_less.bin";
  std::string data_cur = directory + "data_cur.bin";
  std::string data_tmp = directory + "data_tmp.bin";
  std::string output_bin = directory + "output.bin";
  std::string degree = directory + "degree.bin";
  ConvertCSVtoBinary(input, input_bin, B);
  bsort<std::array<int, 2>>(input_bin, data_less, directory, std::less<>());
  init_degree(data_less, degree);
  init_data_tmp(data_less, degree, data_tmp);
  float prev_ground_node_value = 0;
  float ground_node_value = 0;
  float next_ground_node_value = 0;
  size_t num_vertex = 0;
  BinaryReader<std::pair<float, int>> data_(data_cur, B);
  BinaryReader<std::array<int, 2>> data_less_(data_less, B);
  BinaryReader<int> degree_(degree, B);
  BinaryWriter<std::pair<float, int>> data_tmp_(data_tmp, B);
  for (size_t num_iter = 0; num_iter < MAGIC_CONST; num_iter++) {
    bsort_edge(data_tmp, data_cur, directory);
    data_.Open();
    data_less_.Open();
    degree_.Open();
    data_tmp_.Open();

    std::optional<std::array<int, 2>> edge = data_less_.read();
    std::optional<std::pair<float, int>> next_edge_ = data_.read();
    std::optional<std::pair<int, float>> vertex_value =
        get_vertex_value(data_, next_edge_);
    float new_ground_node = 0;

    while (edge.has_value() || vertex_value.has_value()) {
      int cur_id = std::min(
          (edge.has_value() ? edge.value()[0]
                            : std::numeric_limits<int>::max()),
          (vertex_value.has_value() ? vertex_value.value().first
                                    : std::numeric_limits<int>::max()));
      float cur_rnk = 0.0;

      if (num_iter != 0) {
        cur_rnk += ground_node_value / num_vertex;
      }
      if (vertex_value.has_value() && vertex_value.value().first == cur_id) {
        cur_rnk += vertex_value.value().second;
      }
      if (num_iter == 0) {
        num_vertex++;
      }
      if (edge.has_value() && edge.value()[0] == cur_id) {
        int deg = degree_.read().value();
        new_ground_node += cur_rnk / deg;
        if (num_iter == 0) {
          next_ground_node_value += 1.0 / deg;
        }
        cur_rnk /= deg;
        while (edge.has_value() && edge.value()[0] == cur_id) {
          data_tmp_.write({cur_rnk, edge.value()[1]});
          edge = data_less_.read();
        }
      } else {
        new_ground_node += cur_rnk;
        if (num_iter == 0) {
          next_ground_node_value += 1.0;
        }
      }
      if (vertex_value.has_value() && vertex_value.value().first == cur_id) {
        vertex_value = get_vertex_value(data_, next_edge_);
      }
    }
    data_.Close();
    data_less_.Close();
    degree_.Close();
    data_tmp_.Close();
    prev_ground_node_value = ground_node_value;
    ground_node_value = next_ground_node_value;
    next_ground_node_value = new_ground_node;
    if (std::abs(prev_ground_node_value - ground_node_value) < 1e-6) {
      break;
    }
  }
  bsort_edge(data_tmp, data_cur, directory);
  data_.Open();
  data_less_.Open();
  BinaryWriter<std::pair<int, float>> output_(output_bin, B);
  output_.Open();
  std::optional<std::array<int, 2>> edge = data_less_.read();
  std::optional<std::pair<float, int>> next_edge_ = data_.read();
  std::optional<std::pair<int, float>> vertex_value =
      get_vertex_value(data_, next_edge_);
  while (edge.has_value() || vertex_value.has_value()) {
    int cur_id = std::min(
        (edge.has_value() ? edge.value()[0] : std::numeric_limits<int>::max()),
        (vertex_value.has_value() ? vertex_value.value().first
                                  : std::numeric_limits<int>::max()));

    float cur_rnk = (ground_node_value + next_ground_node_value) / num_vertex;
    if (vertex_value.has_value() && vertex_value.value().first == cur_id) {
      cur_rnk += vertex_value.value().second;
    }
    output_.write({cur_id, cur_rnk});
    if (edge.has_value() && edge.value()[0] == cur_id) {
      while (edge.has_value() && edge.value()[0] == cur_id) {
        edge = data_less_.read();
      }
    }
    if (vertex_value.has_value() && vertex_value.value().first == cur_id) {
      vertex_value = get_vertex_value(data_, next_edge_);
    }
  }
  data_less_.Close();
  data_.Close();
  output_.Close();
  bsort<std::pair<int, float>>(output_bin, output_bin, directory,
                               comparator_vertex_value);
  ConvertBinarytoCSV(output_bin, output, B);
  std::remove(input_bin.c_str());
  std::remove(output_bin.c_str());
  std::remove(data_cur.c_str());
  std::remove(data_less.c_str());
  std::remove(data_tmp.c_str());
  std::remove(degree.c_str());
}
