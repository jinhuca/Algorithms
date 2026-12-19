module;

// Merge sort — the classic stable divide-and-conquer sort. Recursively split the
// range in half, sort each half, then merge the two sorted runs by repeatedly
// taking the smaller head. Θ(n log n) in all cases (best = average = worst), stable,
// but needs O(n) auxiliary space for the merge buffer. Emits a compare between the
// two run heads and an `overwrite` as each merged value is written back, so a
// visualizer shows the two runs interleaving into place.

export module algorithms.sort.efficient_sorts.merge;

import std;
import algorithms.sort.seq;
import algorithms.sort.trace;

export namespace algorithms::sort {
  namespace detail {
    template <typename It, typename Buf, typename Compare>
    void merge_runs(It a, Buf buf,
      std::size_t lo, std::size_t mid, std::size_t hi,
      Compare& cmp, const tracer& trace) {
      std::size_t i = lo, j = mid, k = lo;
      while(i < mid && j < hi) {
        trace({.kind = evt::compare, .i = i, .j = j, .line = 2});
        if(cmp(a[j], a[i])) buf[k++] = a[j++];   // strict < keeps it stable (ties take left)
        else                 buf[k++] = a[i++];
      }
      while(i < mid) buf[k++] = a[i++];
      while(j < hi)  buf[k++] = a[j++];
      for(std::size_t p = lo; p < hi; ++p) {
        a[p] = buf[p];
        trace({.kind = evt::overwrite, .i = p, .value = value_of(a[p]), .line = 4});
      }
    }

    template <typename It, typename Buf, typename Compare>
    void merge_sort_rec(It a, Buf buf,
      std::size_t lo, std::size_t hi, Compare& cmp, const tracer& trace) {
      if(hi - lo <= 1) return;
      const std::size_t mid = lo + (hi - lo) / 2;
      merge_sort_rec(a, buf, lo, mid, cmp, trace);
      merge_sort_rec(a, buf, mid, hi, cmp, trace);
      merge_runs(a, buf, lo, mid, hi, cmp, trace);
    }
  }  // namespace detail

  template <typename R, typename Compare = less>
    requires sortable<R, Compare>
  void merge_sort(R& data, Compare cmp = {}, const tracer& trace = ignore) {
    using T = std::ranges::range_value_t<R>;
    auto a = std::ranges::begin(data);           // mutable random-access iterator: a[i] is element i
    const std::size_t n = std::ranges::size(data);
    if(n < 2) { if(n == 1) trace({.kind = evt::mark_sorted, .i = 0, .line = 0}); return; }
    std::vector<T> buf(n);
    detail::merge_sort_rec(a, buf.begin(), 0, n, cmp, trace);
    trace({.kind = evt::mark_sorted, .i = 0, .line = 0});
  }
}  // namespace algorithms::sort
