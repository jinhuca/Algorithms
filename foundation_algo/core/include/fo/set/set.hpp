#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of set.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project foundation_algo --ns fo
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the fo core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "fo core requires a C++20 compiler (GCC >= 11)."
#endif

// Header-twin include hints (win over the generator's curated `import std` set, which
// doesn't carry <set>). Keep this list in step with the facilities used below.
#include <set>
#include <initializer_list>
#include <algorithm>
#include <iterator>
#include <concepts>
#include <functional>
#include <utility>
#include <cstddef>

namespace algorithms::foundation {

  // A finite mathematical set: an unordered collection of DISTINCT elements with the
  // usual set algebra. Value semantics — copying yields an independent set. Backed by
  // std::set, so elements stay unique and every set operation is linear in the operand
  // sizes (a single merge pass over the two sorted ranges).
  //
  // `Compare` must induce a strict weak ordering on T (std::strict_weak_order); the
  // default is std::less<T>. The ordering is an implementation detail: mathematically a
  // set is unordered — iteration merely happens to visit elements in `Compare` order.
  //
  // Set *inclusion* is only a PARTIAL order, so it is deliberately exposed through named
  // predicates (is_subset_of, …) rather than operator< / operator<= — overloading those
  // would wrongly imply a total order (and break algorithms::foundation::set inside ordered containers).
  // Operators are reserved for the set algebra that has unambiguous meaning:
  //     A | B  union          A & B  intersection
  //     A - B  difference      A ^ B  symmetric difference      A == B  equality
  template <class T, class Compare = std::less<T>>
    requires std::strict_weak_order<Compare, T, T>
  class set {
  public:
    using value_type = T;
    using size_type = std::size_t;
    using const_iterator = typename std::set<T, Compare>::const_iterator;

    set() = default;
    set(std::initializer_list<T> elems) : m_data(elems) {}
    template <class It>
    set(It first, It last) : m_data(first, last) {}

    // ---- membership & cardinality ----
    [[nodiscard]] bool contains(const T& x) const { return m_data.find(x) != m_data.end(); }
    [[nodiscard]] bool empty() const noexcept { return m_data.empty(); }
    [[nodiscard]] size_type size() const noexcept { return m_data.size(); }   // cardinality |A|

    // ---- element mutation (returns whether the set actually changed) ----
    bool insert(const T& x) { return m_data.insert(x).second; }
    bool insert(T&& x) { return m_data.insert(std::move(x)).second; }
    bool erase(const T& x) { return m_data.erase(x) != 0; }
    void clear() noexcept { m_data.clear(); }

    // ---- iteration (read-only: a set's elements are immutable) ----
    [[nodiscard]] const_iterator begin()  const noexcept { return m_data.begin(); }
    [[nodiscard]] const_iterator end()    const noexcept { return m_data.end(); }
    [[nodiscard]] const_iterator cbegin() const noexcept { return m_data.cbegin(); }
    [[nodiscard]] const_iterator cend()   const noexcept { return m_data.cend(); }

    // ---- set algebra (each returns a new set) ----
    [[nodiscard]] set union_with(const set& o) const {            // A ∪ B
      set r;
      std::set_union(begin(), end(), o.begin(), o.end(),
        std::inserter(r.m_data, r.m_data.end()), cmp());
      return r;
    }
    [[nodiscard]] set intersection(const set& o) const {          // A ∩ B
      set r;
      std::set_intersection(begin(), end(), o.begin(), o.end(),
        std::inserter(r.m_data, r.m_data.end()), cmp());
      return r;
    }
    [[nodiscard]] set difference(const set& o) const {            // A \ B
      set r;
      std::set_difference(begin(), end(), o.begin(), o.end(),
        std::inserter(r.m_data, r.m_data.end()), cmp());
      return r;
    }
    [[nodiscard]] set symmetric_difference(const set& o) const {  // A △ B = (A \ B) ∪ (B \ A)
      set r;
      std::set_symmetric_difference(begin(), end(), o.begin(), o.end(),
        std::inserter(r.m_data, r.m_data.end()), cmp());
      return r;
    }
    // Relative complement Aᶜ = universe \ A. There is no absolute complement for an
    // arbitrary T (no global universe), so the universe is supplied explicitly. Only
    // meaningful when this set ⊆ universe; any element of A outside `universe` simply
    // isn't in universe \ A. The algebra-of-sets laws (see algorithms::foundation::laws) hold for operands
    // drawn from a common universe.
    [[nodiscard]] set complement(const set& universe) const { return universe.difference(*this); }

    // ---- relations (set inclusion is a partial order) ----
    [[nodiscard]] bool is_subset_of(const set& o) const {         // A ⊆ B
      return std::includes(o.begin(), o.end(), begin(), end(), cmp());
    }
    [[nodiscard]] bool is_superset_of(const set& o) const { return o.is_subset_of(*this); }
    [[nodiscard]] bool is_proper_subset_of(const set& o) const {  // A ⊊ B
      return size() < o.size() && is_subset_of(o);
    }
    [[nodiscard]] bool is_proper_superset_of(const set& o) const { return o.is_proper_subset_of(*this); }
    [[nodiscard]] bool is_disjoint_from(const set& o) const {     // A ∩ B = ∅
      auto a = begin(); auto b = o.begin();
      const Compare c = cmp();
      while(a != end() && b != o.end()) {
        if(c(*a, *b))      ++a;
        else if(c(*b, *a)) ++b;
        else                return false;   // a common element
      }
      return true;
    }

    // ---- operators: set-algebra notation ----
    set& operator|=(const set& o) { *this = union_with(o); return *this; }
    set& operator&=(const set& o) { *this = intersection(o); return *this; }
    set& operator-=(const set& o) { *this = difference(o); return *this; }
    set& operator^=(const set& o) { *this = symmetric_difference(o); return *this; }

    friend set  operator|(const set& a, const set& b) { return a.union_with(b); }
    friend set  operator&(const set& a, const set& b) { return a.intersection(b); }
    friend set  operator-(const set& a, const set& b) { return a.difference(b); }
    friend set  operator^(const set& a, const set& b) { return a.symmetric_difference(b); }
    friend bool operator==(const set& a, const set& b) = default;   // value (extensional) equality

  private:
    [[nodiscard]] Compare cmp() const { return m_data.key_comp(); }
    std::set<T, Compare> m_data;
  };

  // A total order over algorithms::foundation::set<T,Compare> intended for KEYING ONLY — e.g. storing sets
  // inside another algorithms::foundation::set (a set-of-sets) or a std::map. It is the lexicographic order of
  // the two sorted element ranges, NOT set inclusion: inclusion is merely partial and is
  // exposed through the named predicates (is_subset_of, …). Two sets are set_less-equal
  // (neither precedes the other) iff they are equal as sets, so this is a strict weak
  // order suitable for the standard ordered containers.
  template <class T, class Compare = std::less<T>>
  struct set_less {
    [[nodiscard]] bool operator()(const set<T, Compare>& a, const set<T, Compare>& b) const {
      return std::lexicographical_compare(a.begin(), a.end(), b.begin(), b.end(), Compare{});
    }
  };

}  // namespace algorithms::foundation
