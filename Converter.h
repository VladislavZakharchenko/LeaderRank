
void ConvertCSVtoBinary(const std::string& filename_input,
                        const std::string& filename_output, const size_t B) {
  FILE* input = fopen(filename_input.c_str(), "rb");
  FILE* output = fopen(filename_output.c_str(), "wb");
  std::vector<char> data_input(B);
  std::vector<int> data_output;
  data_output.reserve(B);
  int lst_num = 0;
  while (true) {
    size_t sz = fread(data_input.data(), 1, B, input);
    size_t ptr = 0;
    while (true) {
      int num = lst_num;
      lst_num = 0;
      bool neg = false;
      while (ptr < sz && data_input[ptr] != ' ' && data_input[ptr] != '\n') {
        if (data_input[ptr] == '-') {
          neg = true;
        } else {
          num = (num << 1) + (num << 3) + data_input[ptr] - '0';
        }
        ptr++;
      }
      if (neg) num *= -1;
      if (ptr == sz) {
        lst_num = num;
        break;
      }
      ptr++;
      data_output.emplace_back(num);
    }
    if (data_output.size() >= B) {
      fwrite(data_output.data(), sizeof(int), data_output.size(), output);
      data_output.clear();
    }
    if (sz != B) break;
  }
  data_output.emplace_back(lst_num);
  fwrite(data_output.data(), sizeof(int), data_output.size(), output);
  fclose(input);
  fclose(output);
}

void ConvertBinarytoCSV(const std::string& filename_input,
                        const std::string& filename_output, const size_t B) {
  FILE* input = fopen(filename_input.c_str(), "rb");
  FILE* output = fopen(filename_output.c_str(), "w");
  std::vector<std::pair<int, float>> data_input(B);
  while (true) {
    size_t sz =
        fread(data_input.data(), sizeof(std::pair<int, float>), B, input);
    for (size_t i = 0; i < sz; i++) {
      fprintf(output, "%d %f\n", data_input[i].first, data_input[i].second);
    }
    if (sz != B) break;
  }
  fclose(input);
  fclose(output);
}