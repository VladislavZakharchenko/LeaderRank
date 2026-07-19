#include <array>
#include <vector>
#include <string>
#include <cstdio>
#include <optional>

inline std::optional<std::array<int, 2>> read_array_2(FILE* file) {
    int arg1, arg2;
    std::optional<std::array<int, 2>> res;
    if (fscanf(file, "%d %d\n", &arg1, &arg2) == 2) {
        res = {arg1, arg2};
    }
    return res;
}

inline std::optional<std::pair<float, std::array<int, 3>>> read_array_4(FILE* file) {
    float arg1;
    int arg2, arg3, arg4;
    std::optional<std::pair<float, std::array<int, 3>>> res;
    if (fscanf(file, "%f %d %d %d\n", &arg1, &arg2, &arg3, &arg4) == 4) {
        res = {arg1, {arg2, arg3, arg4}};
    }
    return res;
}

inline std::optional<std::pair<int, float>> read_vertex_value(FILE* file) {
    int arg1;
    float arg2;
    std::optional<std::pair<int, float>> res;
    if (fscanf(file, "%d %f\n", &arg1, &arg2) == 2) {
        res = {arg1, arg2};
    }
    return res;
}

inline std::optional<int> read_int(FILE* file) {
    int arg1;
    std::optional<int> res;
    if (fscanf(file, "%d\n", &arg1) == 1) {
        res = {arg1};
    }
    return res;
}

inline void write_int_bin(FILE* file, int value) {
    fwrite(&value, sizeof(int), 1, file);
}

inline void write_array_2(FILE* file, const std::array<int, 2>& arr) {
    fprintf(file, "%d %d\n", arr[0], arr[1]);
}

inline void write_array_4(FILE* file, const std::pair<float, std::array<int, 3>>& arr) {
    fprintf(file, "%f %d %d %d\n", arr.first, arr.second[0], arr.second[1], arr.second[2]);
}

inline std::optional<std::array<int, 2>> read_array_2_bin(FILE* file) {
    std::array<int, 2> res;
    if (fread(res.data(), sizeof(int), 2, file) == 2) {
        return res;
    }
    return std::nullopt;
}

inline std::optional<std::pair<float, std::array<int, 3>>> read_array_4_bin(FILE* file) {
    float arg1;
    std::array<int, 3> arg2;
    if (fread(&arg1, sizeof(float), 1, file) == 1 && fread(arg2.data(), sizeof(int), 3, file) == 3) {
        return {{arg1, arg2}};
    }
    return std::nullopt;
}

inline std::optional<std::pair<int, float>> read_vertex_value_bin(FILE* file) {
    int arg1;
    float arg2;
    if (fread(&arg1, sizeof(int), 1, file) == 1 && fread(&arg2, sizeof(float), 1, file) == 1) {
        return {{arg1, arg2}};
    }
    return std::nullopt;
}

inline std::optional<int> read_int_bin(FILE* file) {
    int arg1;
    if (fread(&arg1, sizeof(int), 1, file) == 1) {
        return arg1;
    }
    return std::nullopt;
}

inline void write_array_2_bin(FILE* file, const std::array<int, 2>& arr) {
    fwrite(arr.data(), sizeof(int), 2, file);
}

inline void write_array_4_bin(FILE* file, const std::pair<float, std::array<int, 3>>& arr) {
    fwrite(&arr.first, sizeof(float), 1, file);
    fwrite(arr.second.data(), sizeof(int), 3, file);
}

inline void write_vertex_value_bin(FILE* file, const std::pair<int, float>& value) {
    fwrite(&value.first, sizeof(int), 1, file);
    fwrite(&value.second, sizeof(float), 1, file);
}

inline void write_vertex_value(FILE* file, const std::pair<int, float>& value) {
    fprintf(file, "%d %lf\n", value.first, value.second);
}

inline bool comparator_array_4(const std::pair<float, std::array<int, 3>>& a, const std::pair<float, std::array<int, 3>>& b) {
    return a.second[2] < b.second[2];
}

inline bool comparator_vertex_value(const std::pair<int, float>& a, const std::pair<int, float>& b) {
    return a.second > b.second;
}

template<typename T>
inline void write_block(FILE* file, const std::vector<T>& vec) {
    fwrite(vec.data(), sizeof(T), vec.size(), file);
}

inline std::optional<std::pair<int, float>> get_vertex_value(FILE* data_, std::optional<std::pair<float, std::array<int, 3>>>& next_edge_) {
    if (!next_edge_.has_value()) {
        return std::nullopt;
    }
    int cur_id = next_edge_.value().second[2];
    float cur_rnk = 0;
    while (next_edge_.has_value() && next_edge_.value().second[2] == cur_id) {
        cur_rnk += next_edge_.value().first / next_edge_.value().second[0];
        next_edge_ = read_array_4_bin(data_);
    }
    return {{cur_id, cur_rnk}};
}

template <typename T, typename Reader, typename Writer>
void Converter(const std::string& filename_input, const std::string& filename_output, const std::string& input_mode,
    const std::string& output_mode, Reader reader, Writer writer) {
    FILE* input = fopen(filename_input.c_str(), input_mode.c_str());
    FILE* output = fopen(filename_output.c_str(), output_mode.c_str());
    std::optional<T> el = reader(input);
    while (el.has_value()) {
        writer(output, el.value());
        el = reader(input);
    }
    fclose(input);
    fclose(output);
}