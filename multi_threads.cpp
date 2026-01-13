#include <cmath>
#include <concepts>
#include <ranges>
#include <span>
#include <thread>
#include <vector>

template <typename T>
concept Sine = requires(T x) {
  { std::sin(x) } -> std::convertible_to<T>;
};

template <Sine T> auto sin_seq(const std::vector<T> &v) {
  return v | std::views::transform([](T x) { return std::sin(x); }) |
         std::ranges::to<std::vector>();
}

template <Sine T> auto sin_par(const std::vector<T> &v) {
  std::vector<T> result(v.size());
  size_t n = std::jthread::hardware_concurrency();
  size_t chunk = (v.size() + n - 1) / n;

  std::vector<std::jthread> workers;
  for (size_t i = 0, start = 0; start < v.size(); ++i, start += chunk) {
    size_t len = std::min(chunk, v.size() - start);
    workers.emplace_back([=, in = std::span(v).subspan(start, len),
                          out = std::span(result).subspan(start, len)] {
      for (auto [x, y] : std::views::zip(in, out))
        y = std::sin(x);
    });
  }
  return result;
}