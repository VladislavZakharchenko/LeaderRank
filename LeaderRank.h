#include <array>
#include <string>
#include <iostream>
#include <optional>
#include <numeric>
#include "ReadersWriters.h"
#include "BSort.h"

inline void init_degree(const std::string& data, const std::string& degree) {
    FILE* data_ = fopen(data.c_str(), "rb");
    FILE* deg_ = fopen(degree.c_str(), "wb");
    std::optional<int> prev;
    int node_deg = 1;
    std::optional<std::array<int, 2>> cur_edge;
    cur_edge = read_array_2_bin(data_);
    while (cur_edge.has_value()) {
        if (!prev.has_value()) {
            prev = cur_edge.value()[0];
        }
        if (prev.value() != cur_edge.value()[0]) {
            write_int_bin(deg_, node_deg);
            node_deg = 1;
            prev.value() = cur_edge.value()[0];
        }
        node_deg++;
        cur_edge = read_array_2_bin(data_);
    }
    write_int_bin(deg_, node_deg);
    fclose(data_);
    fclose(deg_);
}

inline void init_data_tmp(const std::string& data, const std::string& degree, const std::string& data_tmp) {
    FILE* data_ = fopen(data.c_str(), "rb");
    FILE* deg_ = fopen(degree.c_str(), "rb");
    FILE* data_tmp_ = fopen(data_tmp.c_str(), "wb");
    std::optional<int> prev;
    std::optional<std::array<int, 2>> cur_edge;
    std::optional<int> node_deg;
    cur_edge = read_array_2_bin(data_);
    float value = 1.0;
    while (cur_edge.has_value()) {
        if (!prev.has_value() || prev.value() != cur_edge.value()[0]) {
            node_deg = read_int_bin(deg_);
            prev = cur_edge.value()[0];
        }
        write_array_4_bin(data_tmp_, {value, {node_deg.value(), cur_edge.value()[0], cur_edge.value()[1]}});
        cur_edge = read_array_2_bin(data_);
    }
    fclose(data_);
    fclose(deg_);
    fclose(data_tmp_);
}

enum {
    MAGIC_CONST = 100,
};

inline void GetLeaderRank(const std::string &input, const std::string &output, const std::string &directory = "") {
    std::string input_bin = directory + "input.bin";
    std::string data_less = directory + "data_less.bin";
    std::string data_cur = directory + "data_cur.bin";
    std::string data_tmp = directory + "data_tmp.bin";
    std::string output_bin = directory + "output.bin";
    std::string degree = directory + "degree.bin";
    Converter<std::array<int, 2>>(input, input_bin, "r", "wb", read_array_2, write_array_2_bin);
    bsort<std::array<int, 2> >(input_bin, data_less, directory, read_array_2_bin, write_array_2_bin, std::less<>());
    init_degree(data_less, degree);
    init_data_tmp(data_less, degree, data_tmp);
    float prev_ground_node_value = 0;
    float ground_node_value = 0;
    float next_ground_node_value = 0;
    size_t num_vertex = 0;
    bsort<std::pair<float, std::array<int, 3> > >(data_tmp, data_cur, directory, read_array_4_bin, write_array_4_bin,
                                                       comparator_array_4);
    for (size_t num_iter = 0; num_iter < MAGIC_CONST; num_iter++) {
        FILE *data_ = fopen(data_cur.c_str(), "rb");
        FILE *data_less_ = fopen(data_less.c_str(), "rb");
        FILE *degree_ = fopen(degree.c_str(), "rb");
        FILE *data_tmp_ = fopen(data_tmp.c_str(), "wb");
        std::optional<std::array<int, 2> > edge = read_array_2_bin(data_less_);
        std::optional<std::pair<float, std::array<int, 3>>> next_edge_ = read_array_4_bin(data_);
        std::optional<std::pair<int, float> > vertex_value = get_vertex_value(data_, next_edge_);
        float new_ground_node = 0;
        while (edge.has_value() || vertex_value.has_value()) {
            int cur_id = std::min((edge.has_value() ? edge.value()[0] : std::numeric_limits<int>::max()),
                                  (vertex_value.has_value()
                                       ? vertex_value.value().first
                                       : std::numeric_limits<int>::max()));
            float cur_rnk = 0.0;
            if (num_iter) {
                cur_rnk += ground_node_value / num_vertex;
            }
            if (vertex_value.has_value() && vertex_value.value().first == cur_id) {
                cur_rnk += vertex_value.value().second;
            }
            if (num_iter == 0) {
                num_vertex++;
            }
            if (edge.has_value() && edge.value()[0] == cur_id) {
                int deg = read_int_bin(degree_).value();
                new_ground_node += cur_rnk / deg;
                if (num_iter == 0) {
                    next_ground_node_value += 1.0 / deg;
                }
                while (edge.has_value() && edge.value()[0] == cur_id) {
                    write_array_4_bin(data_tmp_, {cur_rnk, {deg, edge.value()[0], edge.value()[1]}});
                    edge = read_array_2_bin(data_less_);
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
        fclose(degree_);
        fclose(data_less_);
        fclose(data_tmp_);
        fclose(data_);
        prev_ground_node_value = ground_node_value;
        ground_node_value = next_ground_node_value;
        next_ground_node_value = new_ground_node;
        bsort<std::pair<float, std::array<int, 3> > >(data_tmp, data_cur, directory, read_array_4_bin, write_array_4_bin,
                                                       comparator_array_4);
        if (std::abs(prev_ground_node_value - ground_node_value) < 1e-6) {
            break;
        }
    }
    FILE *data_ = fopen(data_cur.c_str(), "rb");
    FILE *data_less_ = fopen(data_less.c_str(), "rb");
    FILE *output_ = fopen(output_bin.c_str(), "wb");
    std::optional<std::array<int, 2> > edge = read_array_2_bin(data_less_);
    std::optional<std::pair<float, std::array<int, 3>>> next_edge_ = read_array_4_bin(data_);
    std::optional<std::pair<int, float> > vertex_value = get_vertex_value(data_, next_edge_);
    while (edge.has_value() || vertex_value.has_value()) {
        int cur_id = std::min((edge.has_value() ? edge.value()[0] : std::numeric_limits<int>::max()),
            (vertex_value.has_value() ? vertex_value.value().first : std::numeric_limits<int>::max()));

        float cur_rnk = (ground_node_value + next_ground_node_value) / num_vertex;
        if (vertex_value.has_value() && vertex_value.value().first == cur_id) {
            cur_rnk += vertex_value.value().second;
        }
        write_vertex_value_bin(output_, {cur_id, cur_rnk});
        if (edge.has_value() && edge.value()[0] == cur_id) {
            while (edge.has_value() && edge.value()[0] == cur_id) {
                edge = read_array_2_bin(data_less_);
            }
        }
        if (vertex_value.has_value() && vertex_value.value().first == cur_id) {
            vertex_value = get_vertex_value(data_, next_edge_);
        }
    }
    fclose(data_);
    fclose(data_less_);
    fclose(output_);
    bsort<std::pair<int, float>>(output_bin, output_bin, directory, read_vertex_value_bin, write_vertex_value_bin, comparator_vertex_value);
    Converter<std::pair<int, float>>(output_bin, output, "rb", "w", read_vertex_value_bin, write_vertex_value);
    std::remove(input_bin.c_str());
    std::remove(output_bin.c_str());
    std::remove(data_cur.c_str());
    std::remove(data_less.c_str());
    std::remove(data_tmp.c_str());
    std::remove(degree.c_str());
}
