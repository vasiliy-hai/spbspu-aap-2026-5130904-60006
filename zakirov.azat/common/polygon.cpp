#include "shapes/polygon.hpp"
#include <cmath>
#include <stdexcept>

zakirov::Polygon::Polygon(const point_t* points, std::size_t size):
  points_(nullptr),
  size_(size)
{
  const std::size_t min_vertices = 3;
  if (points == nullptr || size < min_vertices)
  {
    throw std::invalid_argument("У многоугольника должно быть хотя бы три вершины");
  }
  double double_area = 0.0;
  for (std::size_t i = 0; i < size; ++i)
  {
    if (!std::isfinite(points[i].x) || !std::isfinite(points[i].y))
    {
      throw std::invalid_argument("Неверные координаты вершины многоугольника");
    }
    const std::size_t next = (i + 1) % size;
    const double x1 = points[i].x - points[0].x;
    const double y1 = points[i].y - points[0].y;
    const double x2 = points[next].x - points[0].x;
    const double y2 = points[next].y - points[0].y;
    double_area += x1 * y2 - x2 * y1;
  }
  if (!std::isfinite(double_area) || double_area == 0.0)
  {
    throw std::invalid_argument("Неверная площадь многоугольника");
  }
  points_ = new point_t[size_];
  for (std::size_t i = 0; i < size_; ++i)
  {
    points_[i] = points[i];
  }
}

zakirov::Polygon::~Polygon()
{
  delete[] points_;
}

double zakirov::Polygon::getArea() const
{
  const double area_divisor = 2.0;
  double double_area = 0.0;
  for (std::size_t i = 0; i < size_; ++i)
  {
    const std::size_t next = (i + 1) % size_;
    const double x1 = points_[i].x - points_[0].x;
    const double y1 = points_[i].y - points_[0].y;
    const double x2 = points_[next].x - points_[0].x;
    const double y2 = points_[next].y - points_[0].y;
    double_area += x1 * y2 - x2 * y1;
  }
  return std::abs(double_area) / area_divisor;
}

zakirov::rectangle_t zakirov::Polygon::getFrameRect() const
{
  const double half = 0.5;
  double min_x = points_[0].x;
  double max_x = points_[0].x;
  double min_y = points_[0].y;
  double max_y = points_[0].y;
  for (std::size_t i = 1; i < size_; ++i)
  {
    if (points_[i].x < min_x)
    {
      min_x = points_[i].x;
    }
    if (points_[i].x > max_x)
    {
      max_x = points_[i].x;
    }
    if (points_[i].y < min_y)
    {
      min_y = points_[i].y;
    }
    if (points_[i].y > max_y)
    {
      max_y = points_[i].y;
    }
  }
  return {max_x - min_x, max_y - min_y, {min_x + (max_x - min_x) * half, min_y + (max_y - min_y) * half}};
}

zakirov::point_t zakirov::Polygon::getCenter() const
{
  const double centroid_factor = 3.0;
  double double_area = 0.0;
  point_t center{0.0, 0.0};
  for (std::size_t i = 0; i < size_; ++i)
  {
    const std::size_t next = (i + 1) % size_;
    const double x1 = points_[i].x - points_[0].x;
    const double y1 = points_[i].y - points_[0].y;
    const double x2 = points_[next].x - points_[0].x;
    const double y2 = points_[next].y - points_[0].y;
    const double cross = x1 * y2 - x2 * y1;
    double_area += cross;
    center.x += (x1 + x2) * cross;
    center.y += (y1 + y2) * cross;
  }
  center.x = points_[0].x + center.x / (centroid_factor * double_area);
  center.y = points_[0].y + center.y / (centroid_factor * double_area);
  return center;
}

void zakirov::Polygon::move(point_t pos)
{
  const point_t center = getCenter();
  move(pos.x - center.x, pos.y - center.y);
}

void zakirov::Polygon::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    points_[i].x += dx;
    points_[i].y += dy;
  }
}

void zakirov::Polygon::scale(double coefficient)
{
  if (!std::isfinite(coefficient) || coefficient <= 0.0)
  {
    throw std::invalid_argument("Коэффициент должен быть положительным");
  }
  const point_t center = getCenter();
  for (std::size_t i = 0; i < size_; ++i)
  {
    points_[i].x = center.x + (points_[i].x - center.x) * coefficient;
    points_[i].y = center.y + (points_[i].y - center.y) * coefficient;
  }
}
