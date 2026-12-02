#include <cstddef>
#include <cassert>

namespace kuryanov
{
  struct p_t {
    int x, y;
  };

  struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };

  bool operator==(p_t lhs, p_t rhs) {
    return lhs.x == rhs.x && lhs.y == rhs.y;
  }

  bool operator!=(p_t lhs, p_t rhs) {
    return !(lhs == rhs);
  }

  template<class T>
  T* extend(const T* a, std::size_t sz, std::size_t d) {
    T* r = new T[sz + d];
    for (std::size_t i = 0; i < sz; ++i) {
      try {
        r[i] = a[i];
      } catch (...) {
        delete[] r;
        throw;
      }
    }
    return r;
  }

  void points(const IDraw& shp, p_t** pts, std::size_t& sz) {
    p_t first = shp.begin();
    p_t current = first;
    std::size_t cap_res = 1, sz_res = 0;
    p_t* res = new p_t[cap_res];

    while (current != first || sz_res == 0) {
      if (sz_res == cap_res) {
        try {
          p_t* tmp = extend(res, sz_res, sz_res);
          delete[] res;
          res = tmp;
          cap_res *= 2;
        } catch (...) {
          delete[] res;
          throw;
        }
      }

      res[sz_res++] = current;
      current = shp.next(current);
    }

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

  struct Seg: IDraw {
    explicit Seg(p_t begin, p_t end);
    p_t begin() const override;
    p_t next(p_t) const override;
  private:
    p_t a;
    p_t b;
  };

  Pt::Pt(p_t t):
    a{t}
  {}

  p_t Pt::begin() const
  {
    return a;
  }

  p_t Pt::next(p_t) const
  {
    return a;
  }

  Seg::Seg(p_t begin, p_t end):
    a{begin},
    b{end}
  {}

  p_t Seg::begin() const
  {
    return a;
  }

  p_t Seg::next(p_t current) const
  {
    if (current == a) {
      return b;
    }
    return a;
  }
}

int main() {
  using namespace kuryanov;

  IDraw* shp = new Pt(p_t{1, 2});
  p_t* dots[1] = {};
  std::size_t sz = 0;

  try {
    points(*shp, dots, sz);
  } catch (...) {
    delete shp;
    return 1;
  }

  assert(sz == 1 && "bad points extraction");
  assert((dots[0][0] == p_t{1, 2}) && "bad point inside");

  delete[] dots[0];
  delete shp;
}
