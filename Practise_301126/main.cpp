#include <iostream>
#include <cstddef>
#include <cassert>
#include "paint.hpp"
int main() {
  int ret = 0;
  using fedoseev::IDraw;
  using fedoseev::Pt;
  using fedoseev::Ort;
  using fedoseev::Axis;
  using fedoseev::p_t;
  using fedoseev::frame_t;
  constexpr size_t SIZE = 5;
  IDraw* shps[SIZE] = {};
  p_t* dots[1] = {};
  char* cnv = nullptr;
  try {
    shps[0] = new Pt(p_t{1, 2}, '*');
    shps[1] = new Pt(p_t{6, 7}, '#');
    shps[2] = new Pt(p_t{-2, -4}, '@');
    shps[3] = new Ort(p_t{0, 0}, Axis::X, '-');
    shps[4] = new Ort(p_t{0, 0}, Axis::Y, '|');
    size_t sz = 0;
    points(shps, SIZE, dots, sz);
    assert(sz == 7 && "bad points extraction");
    assert((dots[0][0] == p_t{1, 2}) && "bad point inside");
    assert(dots[0][1].glyph == '#' && "bad glyph");
    frame_t fr = frame(dots[0], sz);
    cnv = canvas(fr);
    draw(fr, cnv, dots[0], sz);
    out(std::cout, fr, cnv);
  } catch (...) {
    ret = 1;
  }
  delete [] dots[0];
  clear(shps, SIZE);
  delete [] cnv;
  return ret;
}
