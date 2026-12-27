#include "shapes/rectangle.hpp"
#include <cmath>
#include <stdexcept>

zakirov::Rectangle::Rectangle(double width, double height, point_t pos):
  rect_{width, height, pos}
{
  if (!std::isfinite(width) || !std::isfinite(height) || width <= 0.0 || height <= 0.0)
  {
    throw std::invalid_argument("Неверные размеры прямоугольника");
  }
  if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
  {
    throw std::invalid_argument("Неверные координаты центра прямоугольника");
  }
}

double zakirov::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

zakirov::rectangle_t zakirov::Rectangle::getFrameRect() const
{
  return rect_;
}

void zakirov::Rectangle::move(point_t pos)
{
  rect_.pos = pos;
}

void zakirov::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void zakirov::Rectangle::scale(double coefficient)
{
  if (!std::isfinite(coefficient) || coefficient <= 0.0)
  {
    throw std::invalid_argument("Коэффициент должен быть положительным");
  }
  rect_.width *= coefficient;
  rect_.height *= coefficient;
}
