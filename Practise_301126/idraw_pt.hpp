#ifndef IDRAW_PT_HPP
#define IDRAW_PT_HPP
#include "pod_point.hpp"
#include "idraw.hpp"
namespace fedoseev {
  struct Pt: IDraw {
    Pt(p_t t, char symbol);
    p_t begin() const override;
    p_t next(p_t) const override;
    char glyph() const override;
   private:
    p_t a_;
    char glyph_;
  };
}
#endif
