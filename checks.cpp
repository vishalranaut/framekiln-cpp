#include "engine.hpp"
#include <cassert>
int main() {
  using namespace frame;
  auto r = schedule({{8, {}}, {12, {0}}, {8, {1}}});
  assert(r.bytes == 20 && r.barriers.size() == 1);
  assert(r.barriers[0].after == 1 && r.barriers[0].before == 2 &&
         r.barriers[0].block == 0);
  auto empty = schedule({});
  assert(empty.bytes == 0 && empty.allocations.empty() &&
         empty.barriers.empty());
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
  }
  auto expectInvalid = [](auto fn) {
    try {
      fn();
      assert(false);
    } catch (const std::invalid_argument &) {
    }
  };
  expectInvalid([] { schedule({{0, {}}}); });
  expectInvalid([] { schedule({{4, {1}}}); });
  expectInvalid([] { schedule({{4, {0}}}); });

  // The writer is pass 2, but it runs first. Both readers must finish
  // before pass 3 can reuse its block, even with a repeated input.
  auto fan = schedule({{4, {2}}, {6, {2}}, {16, {}}, {15, {0, 1, 1}}});
  const auto &alloc = fan.allocations;
  assert(alloc[2].step == 0);
  assert(alloc[2].last == std::max(alloc[0].step, alloc[1].step));
  assert(alloc[3].block == alloc[2].block);
  assert(fan.barriers.size() == 1);
  auto barrier = fan.barriers.front();
  assert(barrier.before == 3 && barrier.block == alloc[2].block);
  assert(alloc[barrier.after].step == alloc[2].last);
  return 0;
}
