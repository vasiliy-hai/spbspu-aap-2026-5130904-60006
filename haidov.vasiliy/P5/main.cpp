#include <cstddef>
#include <iostream>

#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/diamond.hpp"

namespace haidov
{
  const int CORRECT_RESULT = 0;
  const int INPUT_ERROR = 1;
  const int MEMORY_ERROR = 2;

  const float rect1width = 10.0;
  const float rect1height = 30.0;
  const float rect1x = 5.0;
  const float rect1y = -0.3;

  const float rect2width = 5.0;
  const float rect2height = 12.25;
  const float rect2x = 1.2;
  const float rect2y = -2.14;

  const float sq1width = 5.0;
  const float sq1x = 1.0;
  const float sq1y = 2.0;

  const float sq2width = 7.8;
  const float sq2x = 5.98;
  const float sq2y = -60.3;

  const float diam1width = 3.5;
  const float diam1height = 4.6;
  const float diam1x = 8.0;
  const float diam1y = -5.34;

  const float diam2width = 0.87;
  const float diam2height = 9.35;
  const float diam2x = 1.52;
  const float diam2y = -4.2;

  void print(Shape* const* shapes, size_t shapes_len)
  {
    for (size_t i = 0; i < shapes_len; i++)
    {
      const auto shape = shapes[i];
      std::cout << (*shape) << "\n";
    }
  }

  int lab()
  {
    const size_t shapes_len = 6;
    Rectangle rect1(rect1width, rect1height, {rect1x, rect1y});
    Rectangle rect2(rect2width, rect2height, {rect2x, rect2y});
    Square sq1(sq1width, {sq1x, sq1y});
    Square sq2(sq2width, {sq1x, sq1y});
    Diamond diam1(diam1width, diam1height, {diam1x, diam1y});
    Diamond diam2(diam2width, diam2height, {diam2x, diam2y});
    Shape* const shapes[shapes_len] = {&rect1, &rect2, &sq1, &sq2, &diam1, &diam2};
    print(shapes, shapes_len);
    float x = 0;
    float y = 0;
    float scale = 0;
    if (!(std::cin >> x >> y >> scale))
    {
      std::cerr << "Input error";
      return INPUT_ERROR;
    }
    if (scale < 0)
    {
      std::cerr << "Wrong scale";
      return INPUT_ERROR;
    }
    for (size_t i = 0; i < shapes_len; i++)
    {
      if (i % 2 == 0)
      {
        shapes[i]->move(x, y);
      }
      else
      {
        shapes[i]->move({x, y});
      }
      shapes[i]->scale(scale);
    }
    print(shapes, shapes_len);
    return CORRECT_RESULT;
  }
}

int main()
{
  return haidov::lab();
}
