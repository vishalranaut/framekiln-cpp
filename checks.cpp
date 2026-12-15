#include "engine.hpp"
#include <cassert>
int main() {
  using namespace frame;
  auto r = schedule({{8, {}}, {12, {0}}, {8, {1}}});
  assert(r.bytes == 20 && r.barriers.size() == 1);
  std::vector<Pass> graph;
  for (unsigned i = 0; i < 100; i++) {
    std::vector<unsigned> needs;
    if (i)
      needs.push_back(i - 1);
    if (i > 5)
      needs.push_back(i - 5);
    graph.push_back({1 + i % 11, needs});
  }
  auto a = schedule(graph).allocations;
  for (auto x : a)
    for (auto y : a)
      if (x.step < y.step && x.block == y.block)
        assert(x.last < y.step);
  try {
    schedule({{1, {1}}, {1, {0}}});
    assert(false);
  } catch (const std::invalid_argument &) {
  };
  return 0;
}
