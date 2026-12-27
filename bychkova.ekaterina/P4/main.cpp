#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <iostream>

namespace {
  constexpr std::size_t INITIAL_CAPACITY = 16;
  constexpr std::size_t GROWTH_FACTOR = 2;
  constexpr std::size_t ALPHABET_LENGTH = 26;
  constexpr std::size_t RESULT_BUFFER_SIZE = ALPHABET_LENGTH + 1;
  constexpr int ERROR_EXIT_CODE = 1;
}

namespace bychkova {
  char* readLine(std::istream& in)
  {
    std::size_t cap = INITIAL_CAPACITY;
    std::size_t len = 0;
    char* buf = static_cast< char* >(std::malloc(cap));
    if (buf == nullptr) {
      return nullptr;
    }

    char ch = '\0';
    while (in.get(ch) && ch != '\n') {
      if (len + 1 == cap) {
        const std::size_t next_cap = cap * GROWTH_FACTOR;
        char* const next_buf = static_cast< char* >(std::malloc(next_cap));
        if (next_buf == nullptr) {
          std::free(buf);
          return nullptr;
        }
        for (std::size_t i = 0; i < len; ++i) {
          next_buf[i] = buf[i];
        }
        std::free(buf);
        buf = next_buf;
        cap = next_cap;
      }
      buf[len] = ch;
      ++len;
    }

    if (len == 0 && in.eof()) {
      std::free(buf);
      return nullptr;
    }

    buf[len] = '\0';
    return buf;
  }

  int hasRepeat(const char* str)
  {
    if (str == nullptr || str[0] == '\0') {
      return 0;
    }
    for (std::size_t i = 0; str[i + 1] != '\0'; ++i) {
      if (str[i] == str[i + 1]) {
        return 1;
      }
    }
    return 0;
  }

  char* findMissing(char* dest, const char* src)
  {
    if (dest == nullptr) {
      return nullptr;
    }
    bool seen[ALPHABET_LENGTH] = {};

    if (src != nullptr) {
      for (std::size_t i = 0; src[i] != '\0'; ++i) {
        const unsigned char uch = static_cast< unsigned char >(src[i]);
        if (std::isalpha(uch)) {
          const unsigned char low = static_cast< unsigned char >(std::tolower(uch));
          const std::size_t idx = static_cast< std::size_t >(low - 'a');
          if (idx < ALPHABET_LENGTH) {
            seen[idx] = true;
          }
        }
      }
    }

    std::size_t pos = 0;
    for (std::size_t i = 0; i < ALPHABET_LENGTH; ++i) {
      if (!seen[i]) {
        dest[pos] = static_cast< char >('a' + i);
        ++pos;
      }
    }
    dest[pos] = '\0';
    return dest;
  }
}

int main()
{
  char* const line = bychkova::readLine(std::cin);
  if (line == nullptr) {
    std::cerr << "Failed to allocate memory or read input\n";
    return ERROR_EXIT_CODE;
  }

  char* const missing = static_cast< char* >(std::malloc(RESULT_BUFFER_SIZE));
  if (missing == nullptr) {
    std::free(line);
    std::cerr << "Failed to allocate memory for result\n";
    return ERROR_EXIT_CODE;
  }

  const int repeat = bychkova::hasRepeat(line);
  bychkova::findMissing(missing, line);

  std::cout << repeat << '\n';
  std::cout << missing << '\n';

  std::free(missing);
  std::free(line);
  return 0;
}
