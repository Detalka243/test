#include "idraw_pt.hpp"

fedoseev::Pt::Pt(p_t t, char symbol):
 a_{t},
 glyph_{symbol}
{}
fedoseev::p_t fedoseev::Pt::begin() const
{
  return a_;
}
fedoseev::p_t fedoseev::Pt::next(p_t) const
{
  return a_;
}
char fedoseev::Pt::glyph() const
{
  return glyph_;
}
