#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>

namespace zorin {
  const size_t limit = 10000;
  const int args_error = 1;
  const int data_error = 2;

  long long diagonalSum(const long long * a, size_t n, size_t m, size_t i, size_t j)
  {
    long long sum = 0;
    while (i < n && j < m) {
      sum += a[i * m + j];
      ++i;
      ++j;
    }
    return sum;
  }

  long long minDiagonal(const long long * a, size_t n, size_t m)
  {
    if (n == 0 || m == 0 || (n == 1 && m == 1)) {
      return 0;
    }
    long long best = std::numeric_limits< long long >::max();
    for (size_t j = 1; j < m; ++j) {
      best = std::min(best, diagonalSum(a, n, m, 0, j));
    }
    for (size_t i = 1; i < n; ++i) {
      best = std::min(best, diagonalSum(a, n, m, i, 0));
    }
    return best;
  }

  void spiral(long long * a, size_t n, size_t m)
  {
    long long step = 1;
    size_t top = 0;
    size_t left = 0;
    size_t bottom = n;
    size_t right = m;
    while (top < bottom && left < right) {
      for (size_t j = left; j < right; ++j) {
        a[top * m + j] -= step++;
      }
      ++top;
      --right;
      for (size_t i = top; i < bottom; ++i) {
        a[i * m + right] -= step++;
      }
      if (top < bottom && left < right) {
        --bottom;
        for (size_t j = right; j > left; --j) {
          a[bottom * m + j - 1] -= step++;
        }
        for (size_t i = bottom; i > top; --i) {
          a[(i - 1) * m + left] -= step++;
        }
      }
      ++left;
    }
  }

  int run(std::istream & in, const char * path, long long * a, size_t n, size_t m)
  {
    const size_t size = n * m;
    for (size_t i = 0; i < size; ++i) {
      int value = 0;
      if (!(in >> value)) {
        std::cerr << "Invalid matrix elements\n";
        return data_error;
      }
      a[i] = value;
    }
    in >> std::ws;
    if (!in.eof() || in.bad()) {
      std::cerr << "Unexpected data after the matrix\n";
      return data_error;
    }
    std::ofstream out(path);
    if (!out) {
      std::cerr << "Cannot open output file\n";
      return data_error;
    }
    out << minDiagonal(a, n, m) << '\n';
    spiral(a, n, m);
    out << n << ' ' << m;
    for (size_t i = 0; i < size; ++i) {
      out << ' ' << a[i];
    }
    out << '\n';
    out.close();
    if (!out) {
      std::cerr << "Cannot write output file\n";
      return data_error;
    }
    return 0;
  }
}

int main(const int argc, char ** argv)
{
  constexpr int arg_count = 4;
  constexpr char fixed_mode = '1';
  constexpr char dynamic_mode = '2';
  if (argc != arg_count || (argv[1][0] != fixed_mode && argv[1][0] != dynamic_mode) || argv[1][1] != '\0') {
    std::cerr << "Usage: lab 1|2 input output\n";
    return zorin::args_error;
  }
  std::ifstream in(argv[2]);
  int rows = 0;
  int cols = 0;
  if (!(in >> rows >> cols) || rows < 0 || cols < 0) {
    std::cerr << "Invalid matrix size or input file\n";
    return zorin::data_error;
  }
  const size_t n = static_cast< size_t >(rows);
  const size_t m = static_cast< size_t >(cols);
  const size_t max_size = std::numeric_limits< size_t >::max() / sizeof(long long);
  if (m != 0 && n > max_size / m) {
    std::cerr << "Matrix size overflow\n";
    return zorin::data_error;
  }
  const size_t size = n * m;
  if (argv[1][0] == fixed_mode) {
    if (size > zorin::limit) {
      std::cerr << "Matrix exceeds the fixed array capacity\n";
      return zorin::data_error;
    }
    long long a[zorin::limit];
    return zorin::run(in, argv[3], a, n, m);
  }
  long long * a = nullptr;
  try {
    a = new long long[size];
  } catch (...) {
    std::cerr << "Cannot allocate the matrix\n";
    return zorin::data_error;
  }
  const int result = zorin::run(in, argv[3], a, n, m);
  delete[] a;
  return result;
}
