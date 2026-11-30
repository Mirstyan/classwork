#include <cstddef>
#include <cassert>
struct p_t { int x, y; };
struct IDraw {
  virtual p_t begin() const = 0;
  virtual p_t next(p_t curr) const = 0;
  virtual ~IDraw() = default;
};
bool operator!=(p_t, p_t);
bool operator==(p_t, p_t);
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
  while (shp.begin() != shp.next(first)) {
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

int main() {
  IDraw* shp = new Pt(p_t{1, 2});
  p_t* dots[1] = {};
  size_t sz = 0;
  try {
    points(*shp, dots, sz);
  } catch (...) {
    delete shp;
    return 1;
  }
  assert(sz == 1 && "bad points extraction");
  assert((dots[0][0] == p_t{1, 2}) && "bad point inside");
  delete [] dots[0];
  delete shp;
}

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

