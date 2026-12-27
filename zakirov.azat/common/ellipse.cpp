#include "shapes/ellipse.hpp"
#include <cmath>
#include <stdexcept>

zakirov::Ellipse::Ellipse(point_t pos, double radius_x, double radius_y):
  pos_(pos),
  radius_x_(radius_x),
  radius_y_(radius_y)
{
  if (!std::isfinite(radius_x) || !std::isfinite(radius_y) || radius_x <= 0.0 || radius_y <= 0.0)
  {
    throw std::invalid_argument("Неверные радиусы эллипса");
  }
  if (!std::isfinite(pos.x) || !std::isfinite(pos.y))
  {
    throw std::invalid_argument("Неверные координаты центра эллипса");
  }
}

double zakirov::Ellipse::getArea() const
{
  const double pi = std::acos(-1.0);
  return pi * radius_x_ * radius_y_;
}

zakirov::rectangle_t zakirov::Ellipse::getFrameRect() const
{
  const double diameter_factor = 2.0;
  return {diameter_factor * radius_x_, diameter_factor * radius_y_, pos_};
}

void zakirov::Ellipse::move(point_t pos)
{
  pos_ = pos;
}

void zakirov::Ellipse::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void zakirov::Ellipse::scale(double coefficient)
{
  if (!std::isfinite(coefficient) || coefficient <= 0.0)
  {
    throw std::invalid_argument("Коэффициент должен быть положительным");
  }
  radius_x_ *= coefficient;
  radius_y_ *= coefficient;
}
