#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

struct cdp {
  int16_t min = __INT16_MAX__;
  int16_t max = -__INT16_MAX__;
  int64_t sum = 0;
  int32_t n = 0;
};

int16_t text_to_num(const char* const text) {
  int16_t result = 0;

  bool neg = text[0] == '-';
  size_t i = 0 + (neg ? 1 : 0);
  while (text[i] != '.') {
    auto x = static_cast<u_int16_t>(text[i]) - 48;
    result *= 10;
    result += x;
    i++;
  }
  result *= 10;
  result += static_cast<u_int16_t>(text[i + 1]) - 48;

  return result * (neg ? -1 : 1);
}

int main() {
  std::unordered_map<std::string, cdp> data;

  std::string line;
  while (std::getline(std::cin, line)) {
    const auto split_location = line.find_first_of(";", 0);
    const auto city = line.substr(0, split_location);
    const auto temp = line.substr(split_location + 1);

    const auto num = text_to_num(temp.c_str());

    auto& dp = data[city];
    if (num < dp.min) dp.min = num;
    if (num > dp.max) dp.max = num;
    dp.sum += num;
    dp.n += 1;
  }

  std::vector<std::pair<std::string, cdp>> sorted_data(data.begin(),
                                                       data.end());
  std::sort(sorted_data.begin(), sorted_data.end(),
            [](const auto& a, const auto& b) { return a.first < b.first; });

  std::stringstream out;
  out << "{";

  size_t i = 0;
  for (const auto& dp : sorted_data) {
    auto mean = dp.second.sum / dp.second.n;
    out << dp.first << "=" << dp.second.min / 10 << "." << (dp.second.min % 10)
        << "/" << mean / 10 << "." << (mean % 10) << "/" << dp.second.max / 10
        << "." << (dp.second.max % 10)
        << (i < sorted_data.size() - 1 ? ", " : "");
    i++;
  }
  out << "}";
  std::cout << out.str() << std::endl;

  return 0;
}