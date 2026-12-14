#include "../common/rectangle.hpp"
#include <limits>

namespace haidov
{
  Rectangle::Rectangle(float width, float height, point_t pos):
    rectangle_t{width, height, pos}
  {}

  void Rectangle::move(point_t shift) noexcept
  {
    pos.x = shift.x;
    pos.y = shift.y;
  }

  void Rectangle::move(float shift_x, float shift_y) noexcept
  {
    pos.x += shift_x;
    pos.y += shift_y;
  }

  void Rectangle::scale(float coef) noexcept
  {
    if (coef <= 0)
    {
      return;
    }
    width *= coef;
    height *= coef;
  }

  float Rectangle::getArea() const noexcept
  {
    return width * height;
  }

  rectangle_t Rectangle::getFrameRect() const noexcept
  {
    return rectangle_t{width, height, pos};
  }

  std::ostream &Rectangle::serialize(std::ostream &os) const noexcept
  {
    return os << "Rectangle: { x : " << pos.x << ", y: " << pos.y << ", width: " << width << ", height: " << height
              << " }";
  }

  Shape *Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
