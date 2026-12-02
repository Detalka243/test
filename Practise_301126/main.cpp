#include <cstddef>
#include <cassert>
namespace fedoseev
{
  struct p_t { int x, y; };
  struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };
  bool operator==(p_t point1, p_t point2)
  {
    return (point1.x == point2.x && point1.y == point2.y);
  }
  bool operator!=(p_t point1, p_t point2)
  {
    return !(point1 == point2);
  }
  template< class T >
  T* extend(const T* a, size_t sz, size_t d) {
    T* r = new T[sz + d];
    for (size_t i = 0; i < sz; ++i) {
      try {
        r[i] = a[i];
      } catch (...) {
        delete [] r;
        throw;
      }
    }
    return r;
  }

  void points(const IDraw& shp, p_t** pts, size_t& sz) {
    p_t first = shp.begin();
    size_t cap_res = 1, sz_res = 0;
    p_t* res = new p_t[cap_res];
    do {
      if (sz_res == cap_res) {
        try {
          p_t* tmp = extend(res, sz_res, sz_res);
          delete [] res;
          res = tmp;
          cap_res *= 2;
        } catch (...) {
          delete [] res;
          throw;
        }
      }
      res[sz_res++] = first;
      first = shp.next(first);
    } while (shp.begin() != first);
    sz = sz_res;
    *pts = res;
  }
  struct Pt: IDraw {
    explicit Pt(p_t t);
    p_t begin() const override;
    p_t next(p_t) const override;
   private:
    p_t a;
  };
  enum AXIS { X, Y };

  struct Ort : IDraw {
    Ort(p_t origin, AXIS axis):
      origin_(origin),
      axis_(axis)
    {}

    p_t begin() const override {
      return origin_;
    }

    p_t next(p_t curr) const override {
      if (curr == origin_) {
        if (axis_ == AXIS::X) {
          return p_t{origin_.x + 1, origin_.y};
        }
        return p_t{origin_.x, origin_.y + 1};
      }
      return origin_;
    }
   private:
    p_t origin_;
    AXIS axis_;
  };
}

int main() {
  fedoseev::IDraw* shp = new fedoseev::Pt(fedoseev::p_t{1, 2});
  fedoseev::p_t* dots[1] = {};
  size_t sz = 0;
  try {
    fedoseev::points(*shp, dots, sz);
  } catch (...) {
    delete shp;
    return 1;
  }
  assert(sz == 1 && "bad points extraction");
  assert((dots[0][0] == fedoseev::p_t{1, 2}) && "bad point inside");
  delete [] dots[0];
  delete shp;

  fedoseev::IDraw* ort = new fedoseev::Ort(fedoseev::p_t{0, 0}, fedoseev::AXIS::X);
  fedoseev::p_t* ort_dots = nullptr;
  size_t ort_sz = 0;
  try {
    fedoseev::points(*ort, &ort_dots, ort_sz);
  } catch (...) {
    delete ort;
    return 1;
  }
  assert(ort_sz == 2 && "bad ort size");
  assert((ort_dots[0] == fedoseev::p_t{0, 0}) && "bad ort start");
  assert((ort_dots[1] == fedoseev::p_t{1, 0}) && "bad ort end");
  delete [] ort_dots;
  delete ort;
}

fedoseev::Pt::Pt(p_t t):
 a{t}
{}
fedoseev::p_t fedoseev::Pt::begin() const
{
  return a;
}
fedoseev::p_t fedoseev::Pt::next(p_t) const
{
  return a;
}
