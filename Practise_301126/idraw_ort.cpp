#include "idraw_ort.hpp"

fedoseev::Ort::Ort(p_t origin, Axis axis, char symbol):
  origin_(origin),
  axis_(axis),
  glyph_(symbol)
{}
fedoseev::p_t fedoseev::Ort::begin() const
{
  return origin_;
}
fedoseev::p_t fedoseev::Ort::next(p_t curr) const
{
  if (curr == origin_) {
    if (axis_ == Axis::X) {
      return p_t{origin_.x + 1, origin_.y};
    }
    return p_t{origin_.x, origin_.y + 1};
  }
  return origin_;
}
char fedoseev::Ort::glyph() const
{
  return glyph_;
}
