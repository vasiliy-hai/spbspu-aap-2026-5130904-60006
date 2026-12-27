#include <cstddef>
#include <exception>
#include <iostream>
#include <limits>

namespace zakirov {
  const int ERROR_MEMORY = 1;
  const int ERROR_IO = 2;
  const char OLD_CHAR = 'c';
  const char NEW_CHAR = 'b';

  int countLetters(const char *str);
  char *replaceChars(char *result, const char *str, char old_char, char new_char);
  char *readLine(int &error);
  std::size_t getLength(const char *str);
}

int zakirov::countLetters(const char *str)
{
  int count = 0;
  for (const char *p = str; *p != '\0'; ++p) {
    if (((*p >= 'a') && (*p <= 'z')) || ((*p >= 'A') && (*p <= 'Z'))) {
      const char *q = str;
      while (q != p && *q != *p) {
        ++q;
      }
      if (q == p) {
        ++count;
      }
    }
  }
  return count;
}

char *zakirov::replaceChars(char *result, const char *str, const char old_char, const char new_char)
{
  std::size_t i = 0;
  while (str[i] != '\0') {
    result[i] = str[i];
    if (str[i] == old_char) {
      result[i] = new_char;
    }
    ++i;
  }
  result[i] = '\0';
  return result;
}

char *zakirov::readLine(int &error)
{
  std::size_t capacity = 10;
  std::size_t size = 0;
  char *str = nullptr;
  try {
    str = new char[capacity];
    char symbol = 0;
    while (std::cin.get(symbol) && (symbol != '\n')) {
      if (size == capacity - 1) {
        const std::size_t maxSize = std::numeric_limits< std::size_t >::max();
        if (capacity == maxSize) {
          delete[] str;
          error = ERROR_MEMORY;
          return nullptr;
        }
        std::size_t new_capacity = maxSize;
        if (capacity <= maxSize / 2) {
          new_capacity = capacity * 2;
        }
        char *const newStr = new char[new_capacity];
        for (std::size_t i = 0; i < size; ++i) {
          newStr[i] = str[i];
        }
        delete[] str;
        str = newStr;
        capacity = new_capacity;
      }
      str[size] = symbol;
      ++size;
    }
  } catch (const std::exception &) {
    delete[] str;
    error = ERROR_MEMORY;
    return nullptr;
  }
  str[size] = '\0';
  if (!std::cin && (!std::cin.eof() || size == 0)) {
    delete[] str;
    error = ERROR_IO;
    return nullptr;
  }
  return str;
}

std::size_t zakirov::getLength(const char *str)
{
  std::size_t length = 0;
  while (str[length] != '\0') {
    ++length;
  }
  return length;
}

int main()
{
  int error = 0;
  char *const str = zakirov::readLine(error);
  if (str == nullptr) {
    if (error == zakirov::ERROR_MEMORY) {
      std::cerr << "Not enough memory\n";
    } else {
      std::cerr << "Input error\n";
    }
    return error;
  }
  const std::size_t length = zakirov::getLength(str);
  char *result = nullptr;
  try {
    result = new char[length + 1];
  } catch (const std::exception &) {
    delete[] str;
    std::cerr << "Not enough memory\n";
    return zakirov::ERROR_MEMORY;
  }
  zakirov::replaceChars(result, str, zakirov::OLD_CHAR, zakirov::NEW_CHAR);
  std::cout << zakirov::countLetters(str) << '\n' << result << std::endl;
  delete[] result;
  delete[] str;
  if (!std::cout) {
    std::cerr << "Output error\n";
    return zakirov::ERROR_IO;
  }
  return 0;
}
