#include "ellipse.hpp"
#include <cmath>
#include <stdexcept>

podvalnyj::Ellipse::Ellipse(point_t pos, double radius_x, double radius_y):
  pos_(pos),
  radius_x_(radius_x),
  radius_y_(radius_y)
{
  if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !(radius_x > 0.0) || !std::isfinite(radius_x)
      || !(radius_y > 0.0) || !std::isfinite(radius_y))
  {
    throw std::invalid_argument("Invalid ellipse");
  }
}

double podvalnyj::Ellipse::getArea() const
{
  const double PI = std::acos(-1.0);
  return PI * radius_x_ * radius_y_;
}

podvalnyj::rectangle_t podvalnyj::Ellipse::getFrameRect() const
{
  return {pos_, 2 * radius_x_, 2 * radius_y_};
}

void podvalnyj::Ellipse::move(point_t pos)
{
  pos_ = pos;
}

void podvalnyj::Ellipse::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void podvalnyj::Ellipse::scale(double factor)
{
  if (!(factor > 0.0) || !std::isfinite(factor))
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  radius_x_ *= factor;
  radius_y_ *= factor;
}
