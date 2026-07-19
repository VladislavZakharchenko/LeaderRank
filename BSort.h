#include <algorithm>
#include <vector>
#include <string>
#include <cstdio>
#include <optional>
#include <thread>

template <typename T, typename Reader, typename Writer, typename Comparator = std::less<T>>
void merge(FILE* left, FILE* right, FILE* res, Reader reader, Writer writer, Comparator comparator) {
    std::optional<T> value_left;
    std::optional<T> value_right;
    value_left = reader(left);
    value_right = reader(right);
    while (value_left.has_value() && value_right.has_value()) {
        if (comparator(value_left.value(), value_right.value())) {
            writer(res, value_left.value());
            value_left = reader(left);
        }
        else {
            writer(res, value_right.value());
            value_right = reader(right);
        }
    }
    while (value_left.has_value()) {
        writer(res, value_left.value());
        value_left = reader(left);
    }
    while (value_right.has_value()) {
        writer(res, value_right.value());
        value_right = reader(right);
    }
}

template <typename T, typename Reader, typename Writer, typename Comparator = std::less<T>>
void bsort(const std::string& filename_input, const std::string& filename_output, const std::string& directory,
    Reader reader, Writer writer, Comparator comparator, const size_t B = (1 << 23)) {
    std::vector<T> buff;
    buff.reserve(B);
    std::vector<std::string> position;
    size_t num = 0;
    FILE* data = fopen(filename_input.c_str(), "rb");
    while (true) {
        std::optional<T> el = reader(data);
        if (!el.has_value()) {
            break;
        }
        buff.emplace_back(el.value());
        if (buff.size() == B) {
            std::sort(buff.begin(), buff.end(), comparator);
            std::string pos = directory + std::to_string(num++) + ".bin";
            FILE* cur = fopen(pos.c_str(), "wb");
            write_block(cur, buff);
            fclose(cur);
            position.emplace_back(pos);
            buff.clear();
        }
    }
    std::sort(buff.begin(), buff.end(), comparator);
    std::string pos = directory + std::to_string(num++) + ".bin";
    FILE* cur = fopen(pos.c_str(), "wb");
    for (size_t i = 0; i < buff.size(); i++) {
        writer(cur, buff[i]);
    }
    fclose(cur);
    position.emplace_back(pos);


    if (position.size() >= 8) {
        size_t num_threads = 4;
        std::vector<std::vector<std::string>> next_pos(num_threads);
        std::vector<std::thread> threads;
        for (int i = 0; i < num_threads; i++) {
            for (int j = i * (position.size() + num_threads - 1) / num_threads; j < std::min<size_t>(position.size(), (i + 1) * (position.size() + num_threads - 1) / num_threads); j++) {
                next_pos[i].emplace_back(position[j]);
            }
        }
        for (int _ = 0; _ < num_threads; _++) {
            threads.emplace_back([&](size_t cur_thread) {
                auto &cur_ = next_pos[cur_thread];
                size_t local_num = 0;
                while (cur_.size() > 1) {
                    std::vector<std::string> next_position;
                    for (int i = 0; i < cur_.size(); i += 2) {
                        if (i + 1 == cur_.size()) {
                            next_position.emplace_back(cur_[i]);
                            break;
                        }
                        std::string left = cur_[i];
                        std::string right = cur_[i + 1];
                        std::string res = directory + std::to_string(local_num++) + "_" + std::to_string(cur_thread)  + ".bin";
                        next_position.emplace_back(res);
                        FILE* file_left = fopen(left.c_str(), "rb");
                        FILE* file_right = fopen(right.c_str(), "rb");
                        FILE* file_res = fopen(res.c_str(), "wb");
                        merge<T>(file_left, file_right, file_res, reader, writer, comparator);
                        fclose(file_left);
                        fclose(file_right);
                        fclose(file_res);
                        std::remove(left.c_str());
                        std::remove(right.c_str());
                    }
                    std::swap(cur_, next_position);
                }
            }, _);
        }
        for (auto& th :threads) {
            th.join();
        }

        position.clear();
        for (int i = 0; i < num_threads; i++) {
            for (const std::string& s : next_pos[i]) {
                position.emplace_back(s);
            }
        }
    }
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
            FILE* file_left = fopen(left.c_str(), "rb");
            FILE* file_right = fopen(right.c_str(), "rb");
            FILE* file_res = fopen(res.c_str(), "wb");
            merge<T>(file_left, file_right, file_res, reader, writer, comparator);
            fclose(file_left);
            fclose(file_right);
            fclose(file_res);
            std::remove(left.c_str());
            std::remove(right.c_str());
        }
        std::swap(position, next_position);
    }
    FILE* data_ = fopen(position[0].c_str(), "rb");
    FILE* output_ = fopen(filename_output.c_str(), "wb");
    while (true) {
        std::optional<T> el = reader(data_);
        if (!el.has_value()) {
            break;
        }
        writer(output_, el.value());
    }
    fclose(data_);
    fclose(output_);
    std::remove(position[0].c_str());
}