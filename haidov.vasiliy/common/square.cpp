#include "../common/square.hpp"
#include <limits>

namespace haidov
{
  Square::Square(float width, point_t pos)
  {
    width_ = width;
    pos_ = pos;
  }

  void Square::move(point_t shift) noexcept
  {
    pos_.x = shift.x;
    pos_.y = shift.y;
  }

  void Square::move(float shift_x, float shift_y) noexcept
  {
    pos_.x += shift_x;
    pos_.y += shift_y;
  }

  void Square::scale(float coef) noexcept
  {
    if (coef <= 0)
    {
      return;
    }
    width_ *= coef;
  }

  float Square::getArea() const noexcept
  {
    return width_ * width_;
  }

  rectangle_t Square::getFrameRect() const noexcept
  {
    return rectangle_t{width_, width_, pos_};
  }

  std::ostream &Square::serialize(std::ostream &os) const noexcept
  {
    return os << "Square: { x : " << pos_.x << ", y: " << pos_.y << ", width: " << width_ << " }";
  }

  Shape *Square::clone() const
  {
    return new Square(*this);
  }
}
