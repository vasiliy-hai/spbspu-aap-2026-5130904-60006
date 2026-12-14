#include "../common/diamond.hpp"
#include <limits>

namespace haidov
{
  const float notMagicalNumber = 2.0;

  Diamond::Diamond(float width, float height, point_t pos):
    rectangle_t{width, height, pos}
  {}

  void Diamond::move(point_t shift) noexcept
  {
    pos.x = shift.x;
    pos.y = shift.y;
  }

  void Diamond::move(float shift_x, float shift_y) noexcept
  {
    pos.x += shift_x;
    pos.y += shift_y;
  }

  void Diamond::scale(float coef) noexcept
  {
    if (coef <= 0)
    {
      return;
    }
    width *= coef;
    height *= coef;
  }

  float Diamond::getArea() const noexcept
  {
    return width * height / notMagicalNumber;
  }

  rectangle_t Diamond::getFrameRect() const noexcept
  {
    return rectangle_t{width, height, pos};
  }

  std::ostream &Diamond::serialize(std::ostream &os) const noexcept
  {
    return os << "Diamond: { x : " << pos.x << ", y: " << pos.y << ", diagonal width: " << width
              << ", diagonal height: " << height << " }";
  }

  Shape *Diamond::clone() const
  {
    return new Diamond(*this);
  }
}
