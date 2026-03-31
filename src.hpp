// Only allowed header per problem statement
#include <vector>

// Chainable validator implementation
template <typename T>
struct Expect {
  T value;
  bool ok;
  bool negate;

  explicit Expect(const T& v) : value(v), ok(true), negate(false) {}

  // Toggle negation for subsequent conditions
  Expect& Not() {
    negate = !negate;
    return *this;
  }

  // x == y
  template <typename U>
  Expect& toBe(const U& y) {
    bool cond = (value == y);
    if (negate) cond = !cond;
    ok = ok && cond;
    return *this;
  }

  // x in vec
  Expect& toBeOneOf(const std::vector<T>& vec) {
    bool found = false;
    for (typename std::vector<T>::size_type i = 0; i < vec.size(); ++i) {
      if (value == vec[i]) { found = true; break; }
    }
    bool cond = found;
    if (negate) cond = !cond;
    ok = ok && cond;
    return *this;
  }

  // x < y
  template <typename U>
  Expect& lt(const U& y) {
    bool cond = (value < y);
    if (negate) cond = !cond;
    ok = ok && cond;
    return *this;
  }

  // x > y: implemented via y < x
  template <typename U>
  Expect& gt(const U& y) {
    bool cond = (y < value);
    if (negate) cond = !cond;
    ok = ok && cond;
    return *this;
  }

  // x <= y: using < and ==
  template <typename U>
  Expect& le(const U& y) {
    bool cond = (value < y) || (value == y);
    if (negate) cond = !cond;
    ok = ok && cond;
    return *this;
  }

  // x >= y: using < and ==
  template <typename U>
  Expect& ge(const U& y) {
    bool cond = (y < value) || (value == y);
    if (negate) cond = !cond;
    ok = ok && cond;
    return *this;
  }

  // Allow implicit conversion to bool for if/while conditions
  operator bool() const { return ok; }
};

template <typename T>
Expect<T> expect(const T& v) {
  return Expect<T>(v);
}

