#include "rectangle.hpp"
#include <cmath>
#include <stdexcept>

podvalnyj::Rectangle::Rectangle(point_t pos, double width, double height):
  frame_{pos, width, height}
{
  if (!std::isfinite(pos.x) || !std::isfinite(pos.y) || !(width > 0.0) || !std::isfinite(width) || !(height > 0.0)
      || !std::isfinite(height))
  {
    throw std::invalid_argument("Invalid rectangle");
  }
}

double podvalnyj::Rectangle::getArea() const
{
  return frame_.width * frame_.height;
}

podvalnyj::rectangle_t podvalnyj::Rectangle::getFrameRect() const
{
  return frame_;
}

void podvalnyj::Rectangle::move(point_t pos)
{
  frame_.pos = pos;
}

void podvalnyj::Rectangle::move(double dx, double dy)
{
  frame_.pos.x += dx;
  frame_.pos.y += dy;
}

void podvalnyj::Rectangle::scale(double factor)
{
  if (!(factor > 0.0) || !std::isfinite(factor))
  {
    throw std::invalid_argument("Invalid scale factor");
  }
  frame_.width *= factor;
  frame_.height *= factor;
}
