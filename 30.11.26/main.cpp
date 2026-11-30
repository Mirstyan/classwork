struct p_t {int x, y; };


struct IDraw {
  virtual p_t begin() = 0;
  virtual p_t next(p_t curr) = 0;
  // virtual size_t size() const = 0;
  // virtual bool has_next() const = 0;
  virtual ~IDraw() = default;
};

#include <iostream>

int main()
{
  std::cout << "Hello world\n";
}


