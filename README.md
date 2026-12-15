# framekiln-cpp

Plan transient memory reuse across a render graph.

Topologically schedule passes from resource dependencies, derive each output’s last reader, and reuse the smallest free block that fits a new output. Alias records include the last user of the previous resource and the new writer so a backend can insert a barrier.

## Run the checks

Use G++ with C++20 on Linux with address and undefined behavior sanitizers. From the repository root run the same checks as CI.

```sh
bash verify.sh
```

## Executable example

[Source](engine.hpp) · [Full test suite](checks.cpp) · [Design decision](docs/design.md)

Verify that two disjoint lifetimes share capacity and that the allocator reports a barrier. Reject cyclic pass dependencies. The following example is the full contents of `checks.cpp`.

```cpp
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
```

## Limits

One queue, one output per pass and a single compatible memory class. Reuse requires strictly disjoint closed intervals. Returned capacity counts whole blocks and excludes device alignment.

## Further work

Emit Vulkan barriers. See [contribution notes](CONTRIBUTING.md) and [license](LICENSE).
