#include "RaceController.h"

#include <algorithm>
#include <utility>

#include <sa/gen/gen.hpp>
#include <sa/seq/seq.hpp>
#include <sa/simple_sorts/bubble.hpp>
#include <sa/simple_sorts/cocktail.hpp>
#include <sa/simple_sorts/cycle.hpp>
#include <sa/simple_sorts/insertion.hpp>
#include <sa/simple_sorts/selection.hpp>
#include <sa/efficient_sorts/heap.hpp>
#include <sa/efficient_sorts/merge.hpp>
#include <sa/efficient_sorts/quick.hpp>
#include <sa/advanced_sorts/bucket.hpp>
#include <sa/advanced_sorts/counting.hpp>
#include <sa/advanced_sorts/radix.hpp>
#include <sa/advanced_sorts/shell.hpp>

namespace algorithms::sort::studio {

namespace {
    std::vector<double> buildArray(const QString& dist, int n, quint64 seed) {
        const std::size_t sz = static_cast<std::size_t>(n < 1 ? 1 : n);
        if (dist == QStringLiteral("Sorted"))        return algorithms::sort::gen::sorted(sz);
        if (dist == QStringLiteral("Reversed"))      return algorithms::sort::gen::reversed(sz);
        if (dist == QStringLiteral("Nearly sorted")) return algorithms::sort::gen::nearly_sorted(sz, 0, seed);
        if (dist == QStringLiteral("Few unique"))    return algorithms::sort::gen::few_unique(sz, 5, seed);
        if (dist == QStringLiteral("Gaussian"))      return algorithms::sort::gen::gaussian(sz, seed);
        return algorithms::sort::gen::random(sz, seed);
    }

    std::vector<algorithms::sort::step> recordTrace(const QString& algo, const std::vector<double>& initial) {
        std::vector<double> v = initial;
        std::vector<algorithms::sort::step> steps;
        steps.reserve(v.size() * 4);
        auto rec = algorithms::sort::tracer([&steps](const algorithms::sort::step& s) { steps.push_back(s); });
        if (algo == QStringLiteral("Selection"))      algorithms::sort::selection_sort(v, algorithms::sort::less{}, rec);
        else if (algo == QStringLiteral("Insertion")) algorithms::sort::insertion_sort(v, algorithms::sort::less{}, rec);
        else if (algo == QStringLiteral("Cocktail"))  algorithms::sort::cocktail_sort(v, algorithms::sort::less{}, rec);
        else if (algo == QStringLiteral("Cycle"))     algorithms::sort::cycle_sort(v, algorithms::sort::less{}, rec);
        else if (algo == QStringLiteral("Merge"))     algorithms::sort::merge_sort(v, algorithms::sort::less{}, rec);
        else if (algo == QStringLiteral("Quick"))     algorithms::sort::quick_sort(v, algorithms::sort::less{}, rec);
        else if (algo == QStringLiteral("Heap"))      algorithms::sort::heap_sort(v, algorithms::sort::less{}, rec);
        else if (algo == QStringLiteral("Shell"))     algorithms::sort::shell_sort(v, algorithms::sort::less{}, rec);
        else if (algo == QStringLiteral("Radix"))     algorithms::sort::radix_sort(v, rec);
        else if (algo == QStringLiteral("Counting"))  algorithms::sort::counting_sort(v, rec);
        else if (algo == QStringLiteral("Bucket"))    algorithms::sort::bucket_sort(v, rec);
        else                                          algorithms::sort::bubble_sort(v, algorithms::sort::less{}, rec);
        return steps;
    }
}  // namespace

// ---- RaceLane --------------------------------------------------------------
RaceLane::RaceLane(QString name, std::vector<double> initial, std::vector<algorithms::sort::step> steps,
                   QObject* parent)
    : QObject(parent), m_name(std::move(name)), m_initial(std::move(initial)),
      m_steps(std::move(steps)) {
    m_max = 1.0;
    for (double x : m_initial) if (x > m_max) m_max = x;
    reset();
}

void RaceLane::reset() {
    m_current = m_initial;
    m_sorted.assign(static_cast<int>(m_initial.size()), 0);
    m_cursor = -1;
    m_done = m_steps.empty();
    m_rank = 0;
    render();
    emit changed();
}

bool RaceLane::advance() {
    if (m_done || m_cursor + 1 >= static_cast<int>(m_steps.size())) return false;
    ++m_cursor;
    const algorithms::sort::step& s = m_steps[static_cast<std::size_t>(m_cursor)];
    if (s.kind == algorithms::sort::evt::swap && s.i < m_current.size() && s.j < m_current.size())
        std::swap(m_current[s.i], m_current[s.j]);
    else if (s.kind == algorithms::sort::evt::overwrite && s.i < m_current.size())
        m_current[s.i] = s.value;
    else if (s.kind == algorithms::sort::evt::mark_sorted && s.i < static_cast<algorithms::sort::index>(m_sorted.size()))
        m_sorted[static_cast<int>(s.i)] = 1;
    render();
    const bool justFinished = (m_cursor + 1 >= static_cast<int>(m_steps.size()));
    if (justFinished) m_done = true;
    emit changed();
    return justFinished;
}

void RaceLane::render() {
    const int n = static_cast<int>(m_current.size());
    QVector<double> values(n);
    for (int i = 0; i < n; ++i) values[i] = m_current[static_cast<std::size_t>(i)];

    QVector<int> states(n, BarModel::Idle);
    for (int i = 0; i < n; ++i) if (m_sorted[i]) states[i] = BarModel::Sorted;

    if (m_cursor >= 0 && m_cursor < static_cast<int>(m_steps.size())) {
        const algorithms::sort::step& s = m_steps[static_cast<std::size_t>(m_cursor)];
        auto mark = [&](algorithms::sort::index idx, int st) {
            if (idx < static_cast<algorithms::sort::index>(n)) states[static_cast<int>(idx)] = st;
        };
        switch (s.kind) {
            case algorithms::sort::evt::compare:   mark(s.i, BarModel::Comparing); mark(s.j, BarModel::Comparing); break;
            case algorithms::sort::evt::swap:      mark(s.i, BarModel::Swapping); mark(s.j, BarModel::Swapping); break;
            case algorithms::sort::evt::overwrite: mark(s.i, BarModel::Swapping); break;
            case algorithms::sort::evt::cursor:
            case algorithms::sort::evt::read:      mark(s.i, BarModel::Cursor); break;
            default: break;
        }
    }
    m_bars.update(values, states);
}

// ---- RaceController --------------------------------------------------------
RaceController::RaceController(QObject* parent) : QObject(parent) {}

void RaceController::clearLanes() {
    qDeleteAll(m_lanes);
    m_lanes.clear();
    m_finishedCount = 0;
}

void RaceController::start(const QStringList& algos, int n, const QString& distribution, int seed) {
    clearLanes();
    m_size = (n < 2) ? 2 : (n > 400 ? 400 : n);
    const std::vector<double> initial = buildArray(distribution, m_size, static_cast<quint64>(seed));
    for (const QString& algo : algos)
        m_lanes.push_back(new RaceLane(algo, initial, recordTrace(algo, initial), this));
    emit lanesChanged();
    emit finishedChanged();
}

void RaceController::stepAll() {
    bool any = false;
    for (QObject* o : m_lanes) {
        auto* lane = static_cast<RaceLane*>(o);
        if (lane->done()) continue;
        any = true;
        if (lane->advance()) lane->setRank(++m_finishedCount);
    }
    if (any && finished()) emit finishedChanged();
}

void RaceController::resetAll() {
    m_finishedCount = 0;
    for (QObject* o : m_lanes) static_cast<RaceLane*>(o)->reset();
    emit finishedChanged();
}

}  // namespace algorithms::sort::studio
