#pragma once

// ============================================================================
// GENERATED FILE -- DO NOT EDIT.
// Header-only twin of exact_cover.ixx (the C++20 module), produced by
//   py -I scripts/gen_hpp.py --project combinatorics_algo --ns cb
// The .ixx is the source of truth: edit it and re-run the generator. This header
// lets the Qt/MinGW app and the tests use the cb core without C++20 modules /
// `import std`.
// ============================================================================

#if defined(__GNUC__) && !defined(__clang__) && (__GNUC__ < 11)
#  error "cb core requires a C++20 compiler (GCC >= 11)."
#endif

// Header-twin include hints.
#include <optional>
#include <vector>
#include <algorithm>

// Exact-cover SEARCH (Knuth's Algorithm X): given a 0/1 matrix, find a set of rows that covers
// each column exactly once. Implemented with active-row/column flags and the min-column (MRV)
// branching heuristic — the readable cousin of Dancing Links; fast enough for Sudoku. Two
// classic reductions on top: Sudoku and Latin squares.

namespace algorithms::combinatorics::detail {

struct XState {
    int ncols = 0;
    std::vector<std::vector<int>> rowCols;   // row -> the columns it covers
    std::vector<std::vector<int>> colRows;   // column -> the rows covering it
    std::vector<char> colActive;
    std::vector<char> rowActive;
    std::vector<int> solution;               // chosen row indices
};

inline bool x_solve(XState& s) {
    // pick the still-uncovered column covered by the fewest active rows (MRV)
    int best = -1;
    int bestCount = static_cast<int>(s.rowCols.size()) + 1;
    for (int c = 0; c < s.ncols; ++c) {
        if (!s.colActive[c]) continue;
        int cnt = 0;
        for (int r : s.colRows[c]) if (s.rowActive[r]) ++cnt;
        if (cnt < bestCount) { bestCount = cnt; best = c; }
        if (bestCount == 0) break;
    }
    if (best == -1) return true;             // no columns left → every column covered
    if (bestCount == 0) return false;        // a column can't be covered → dead end

    for (int r : s.colRows[best]) {
        if (!s.rowActive[r]) continue;
        s.solution.push_back(r);
        std::vector<int> remCols, remRows;   // deactivate column r's columns and their rows
        for (int c : s.rowCols[r]) {
            if (!s.colActive[c]) continue;
            s.colActive[c] = 0; remCols.push_back(c);
            for (int r2 : s.colRows[c])
                if (s.rowActive[r2]) { s.rowActive[r2] = 0; remRows.push_back(r2); }
        }
        if (x_solve(s)) return true;
        for (int r2 : remRows) s.rowActive[r2] = 1;    // backtrack: restore
        for (int c : remCols) s.colActive[c] = 1;
        s.solution.pop_back();
    }
    return false;
}

}  // namespace algorithms::combinatorics::detail

namespace algorithms::combinatorics {

// One exact cover of {0..num_cols-1}: a set of the given rows (each a list of the columns it
// covers) that together hit every column exactly once. Returns the chosen row indices (sorted),
// or nullopt if no exact cover exists.
[[nodiscard]] inline std::optional<std::vector<int>> exact_cover(int num_cols,
                                                                 std::vector<std::vector<int>> rows) {
    detail::XState s;
    s.ncols = num_cols;
    s.rowCols = std::move(rows);
    s.colRows.assign(static_cast<std::size_t>(num_cols), {});
    for (int r = 0; r < static_cast<int>(s.rowCols.size()); ++r)
        for (int c : s.rowCols[static_cast<std::size_t>(r)]) s.colRows[static_cast<std::size_t>(c)].push_back(r);
    s.colActive.assign(static_cast<std::size_t>(num_cols), 1);
    s.rowActive.assign(s.rowCols.size(), 1);
    if (detail::x_solve(s)) {
        std::sort(s.solution.begin(), s.solution.end());
        return s.solution;
    }
    return std::nullopt;
}

// Solve a 9×9 Sudoku (0 = blank, 1..9 = given) by reducing to exact cover over 324 columns
// (cell / row-digit / column-digit / box-digit constraints). Returns the solved grid, or
// nullopt if the givens admit no solution.
[[nodiscard]] inline std::optional<std::vector<std::vector<int>>> sudoku(
        const std::vector<std::vector<int>>& grid) {
    struct RCD { int r, c, d; };
    std::vector<std::vector<int>> rows;
    std::vector<RCD> meta;
    for (int r = 0; r < 9; ++r)
        for (int c = 0; c < 9; ++c) {
            const int given = grid[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)];
            for (int d = 1; d <= 9; ++d) {
                if (given != 0 && given != d) continue;     // respect the givens
                const int box = (r / 3) * 3 + c / 3;
                rows.push_back({ r * 9 + c,                 // cell (r,c) filled
                                 81 + r * 9 + (d - 1),      // row r has digit d
                                 162 + c * 9 + (d - 1),     // column c has digit d
                                 243 + box * 9 + (d - 1) });// box has digit d
                meta.push_back({ r, c, d });
            }
        }
    const auto sol = exact_cover(324, std::move(rows));
    if (!sol) return std::nullopt;
    std::vector<std::vector<int>> out(9, std::vector<int>(9, 0));
    for (int ri : *sol) {
        const RCD& m = meta[static_cast<std::size_t>(ri)];
        out[static_cast<std::size_t>(m.r)][static_cast<std::size_t>(m.c)] = m.d;
    }
    return out;
}

// One n×n Latin square (symbols 1..n, each once per row and per column) via exact cover over
// 3n² columns (cell / row-symbol / column-symbol). Exists for every n >= 1.
[[nodiscard]] inline std::optional<std::vector<std::vector<int>>> latin_square(int n) {
    if (n <= 0) return std::vector<std::vector<int>>{};
    struct RCS { int r, c, s; };
    const int N2 = n * n;
    std::vector<std::vector<int>> rows;
    std::vector<RCS> meta;
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c)
            for (int s = 0; s < n; ++s) {
                rows.push_back({ r * n + c,            // cell (r,c) filled
                                 N2 + r * n + s,       // row r uses symbol s
                                 2 * N2 + c * n + s });// column c uses symbol s
                meta.push_back({ r, c, s });
            }
    const auto sol = exact_cover(3 * N2, std::move(rows));
    if (!sol) return std::nullopt;
    std::vector<std::vector<int>> out(static_cast<std::size_t>(n), std::vector<int>(static_cast<std::size_t>(n), 0));
    for (int ri : *sol) {
        const RCS& m = meta[static_cast<std::size_t>(ri)];
        out[static_cast<std::size_t>(m.r)][static_cast<std::size_t>(m.c)] = m.s + 1;   // symbols 1..n
    }
    return out;
}

}  // namespace algorithms::combinatorics
