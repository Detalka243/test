#ifndef IDRAW_ORT_HPP
#define IDRAW_ORT_HPP
#include "pod_point.hpp"
#include "idraw.hpp"
namespace fedoseev {
  enum class Axis { X, Y };

  struct Ort: IDraw {
    Ort(p_t origin, Axis axis, char symbol);
    p_t begin() const override;
    p_t next(p_t curr) const override;
    char glyph() const override;
   private:
    p_t origin_;
    Axis axis_;
    char glyph_;
  };
}
#endif
