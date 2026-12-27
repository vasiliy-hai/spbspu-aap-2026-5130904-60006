#include <iostream>
#include <cstddef>
#include <limits>

namespace chizhova
{
  static int run()
  {
    constexpr int k_input_error_code = 1;
    constexpr int k_calculation_error_code = 2;
    constexpr int k_success_code = 0;
    constexpr std::size_t k_single_element_length = 1;
    constexpr int k_one_value_read = 1;
    constexpr int k_two_values_read = 2;
    constexpr std::size_t k_max_count = std::numeric_limits< std::size_t >::max();
    std::size_t max_length = 0;
    std::size_t current_length = 0;
    bool length_overflow = false;
    bool is_first = true;
    int previous_value = 0;
    std::size_t count_greater_less = 0;
    bool count_overflow = false;
    int first_value = 0;
    int second_value = 0;
    int state = 0;
    int current_value = 0;
    while (std::cin >> current_value)
    {
      if (current_value == 0)
      {
        break;
      }
      if (is_first)
      {
        previous_value = current_value;
        current_length = k_single_element_length;
        max_length = k_single_element_length;
        is_first = false;
      }
      else
      {
        if (current_value >= previous_value)
        {
          if (current_length == k_max_count)
          {
            length_overflow = true;
          }
          else
          {
            ++current_length;
          }
        }
        else
        {
          current_length = k_single_element_length;
        }
        if (current_length > max_length)
        {
          max_length = current_length;
        }
        previous_value = current_value;
      }
      if (state == 0)
      {
        first_value = current_value;
        state = k_one_value_read;
      }
      else if (state == k_one_value_read)
      {
        second_value = current_value;
        state = k_two_values_read;
      }
      else
      {
        const int third_value = current_value;
        if ((first_value > second_value) && (second_value > third_value))
        {
          if (count_greater_less == k_max_count)
          {
            count_overflow = true;
          }
          else
          {
            ++count_greater_less;
          }
        }
        first_value = second_value;
        second_value = third_value;
      }
    }
    if (std::cin.fail())
    {
      std::cerr << "Unexpected input\n";
      return k_input_error_code;
    }
    if (length_overflow)
    {
      std::cerr << "MON-INC overflow\n";
    }
    else
    {
      std::cout << max_length << "\n";
    }
    if (count_overflow)
    {
      std::cerr << "GRT-LSS overflow\n";
    }
    else
    {
      std::cout << count_greater_less << "\n";
    }
    if (length_overflow || count_overflow)
    {
      return k_calculation_error_code;
    }
    return k_success_code;
  }
}

int main()
{
  return chizhova::run();
}
