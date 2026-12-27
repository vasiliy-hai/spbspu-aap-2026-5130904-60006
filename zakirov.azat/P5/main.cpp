#include <cctype>
#include <cmath>
#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/ellipse.hpp"
#include "../common/shapes/polygon.hpp"

namespace zakirov
{
  void scaleShapes(Shape* const* shapes, std::size_t size, point_t pos, double coefficient);
  void printRectangle(std::ostream& output, const rectangle_t& rect);
  void printShapes(std::ostream& output, const Shape* const* shapes, std::size_t size);
}

void zakirov::scaleShapes(Shape* const* shapes, std::size_t size, point_t pos, double coefficient)
{
  if (!std::isfinite(coefficient) || coefficient <= 0.0)
  {
    throw std::invalid_argument("Коэффициент должен быть положительным");
  }
  if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
  {
    throw std::invalid_argument("Неверная точка масштабирования");
  }
  for (std::size_t i = 0; i < size; ++i)
  {
    const point_t before = shapes[i]->getFrameRect().pos;
    shapes[i]->move(pos);
    const point_t after = shapes[i]->getFrameRect().pos;
    const double dx = before.x - after.x;
    const double dy = before.y - after.y;
    shapes[i]->scale(coefficient);
    shapes[i]->move(dx * coefficient, dy * coefficient);
  }
}

void zakirov::printRectangle(std::ostream& output, const rectangle_t& rect)
{
  output << "ширина = " << rect.width << ", высота = " << rect.height;
  output << ", центр = (" << rect.pos.x << ", " << rect.pos.y << ")\n";
}

void zakirov::printShapes(std::ostream& output, const Shape* const* shapes, std::size_t size)
{
  if (size == 0)
  {
    throw std::invalid_argument("Нет фигур для вывода");
  }
  const double half = 0.5;
  const rectangle_t first = shapes[0]->getFrameRect();
  double min_x = first.pos.x - first.width * half;
  double max_x = first.pos.x + first.width * half;
  double min_y = first.pos.y - first.height * half;
  double max_y = first.pos.y + first.height * half;
  double total_area = 0.0;
  for (std::size_t i = 0; i < size; ++i)
  {
    const double area = shapes[i]->getArea();
    const rectangle_t rect = shapes[i]->getFrameRect();
    output << "Фигура " << i + 1 << ": площадь = " << area << '\n';
    output << "Ограничивающий прямоугольник: ";
    printRectangle(output, rect);
    total_area += area;
    const double left = rect.pos.x - rect.width * half;
    const double right = rect.pos.x + rect.width * half;
    const double bottom = rect.pos.y - rect.height * half;
    const double top = rect.pos.y + rect.height * half;
    if (left < min_x)
    {
      min_x = left;
    }
    if (right > max_x)
    {
      max_x = right;
    }
    if (bottom < min_y)
    {
      min_y = bottom;
    }
    if (top > max_y)
    {
      max_y = top;
    }
  }
  const point_t center{min_x + (max_x - min_x) * half, min_y + (max_y - min_y) * half};
  const rectangle_t frame{max_x - min_x, max_y - min_y, center};
  output << "Суммарная площадь = " << total_area << '\n';
  output << "Общий ограничивающий прямоугольник: ";
  printRectangle(output, frame);
}

int main()
{
  const std::size_t shape_count = 3;
  zakirov::Shape* shapes[shape_count] = {};
  int result = 0;
  try
  {
    const zakirov::point_t vertices[] = {{0.0, 0.0}, {4.0, 0.0}, {4.0, 2.0}, {0.0, 4.0}};
    const std::size_t vertex_count = sizeof(vertices) / sizeof(vertices[0]);
    const double rectangle_width = 4.0;
    const double rectangle_height = 2.0;
    const zakirov::point_t rectangle_pos{1.0, 1.0};
    const zakirov::point_t ellipse_pos{-2.0, 1.0};
    const double ellipse_radius_x = 2.0;
    const double ellipse_radius_y = 1.0;
    shapes[0] = new zakirov::Rectangle(rectangle_width, rectangle_height, rectangle_pos);
    shapes[1] = new zakirov::Ellipse(ellipse_pos, ellipse_radius_x, ellipse_radius_y);
    shapes[2] = new zakirov::Polygon(vertices, vertex_count);

    std::cout << "1 - прямоугольник, 2 - эллипс, 3 - многоугольник\nДо масштабирования:\n";
    zakirov::printShapes(std::cout, shapes, shape_count);
    std::cout << "Введите x, y и коэффициент масштабирования:\n";
    zakirov::point_t pos{0.0, 0.0};
    double coefficient = 0.0;
    const bool input_valid = static_cast< bool >(std::cin >> pos.x >> pos.y >> coefficient);
    const int next = std::cin.peek();
    if (!input_valid || (next != std::char_traits< char >::eof() && !std::isspace(next)))
    {
      std::cerr << "Не удалось прочитать координаты и коэффициент\n";
      result = 1;
    }
    else if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !std::isfinite(coefficient) || coefficient <= 0.0)
    {
      std::cerr << "Неверные координаты или коэффициент масштабирования\n";
      result = 1;
    }
    else
    {
      zakirov::scaleShapes(shapes, shape_count, pos, coefficient);
      std::cout << "После масштабирования:\n";
      zakirov::printShapes(std::cout, shapes, shape_count);
    }
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    result = 1;
  }
  for (std::size_t i = 0; i < shape_count; ++i)
  {
    delete shapes[i];
  }
  return result;
}
