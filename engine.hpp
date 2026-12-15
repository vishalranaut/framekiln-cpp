#pragma once
#include <algorithm>
#include <limits>
#include <queue>
#include <stdexcept>
#include <vector>
namespace frame {
struct Pass {
  unsigned bytes;
  std::vector<unsigned> inputs;
};
struct Allocation {
  unsigned step, last, block;
};
struct Alias {
  unsigned after, before, block;
};
struct Result {
  std::vector<Allocation> allocations;
  std::vector<Alias> barriers;
  unsigned long long bytes = 0;
};
inline Result schedule(const std::vector<Pass> &passes) {
  unsigned n = passes.size();
  std::vector<std::vector<unsigned>> out(n);
  std::vector<unsigned> count(n), order;
  std::queue<unsigned> q;
  for (unsigned i = 0; i < n; i++) {
    if (!passes[i].bytes)
      throw std::invalid_argument("zero size");
    for (auto v : passes[i].inputs) {
      if (v >= n)
        throw std::invalid_argument("missing");
      out[v].push_back(i);
      count[i]++;
    }
    if (!count[i])
      q.push(i);
  }
  Result r;
  r.allocations.resize(n);
  while (!q.empty()) {
    unsigned i = q.front();
    q.pop();
    unsigned step = order.size();
    order.push_back(i);
    r.allocations[i] = {step, step, 0};
    for (auto v : passes[i].inputs)
      r.allocations[v].last = step;
    for (auto v : out[i])
      if (--count[v] == 0)
        q.push(v);
  }
  if (order.size() != n)
    throw std::invalid_argument("cycle");
  struct Block {
    unsigned size, last;
  };
  std::vector<Block> blocks;
  for (auto i : order) {
    auto &a = r.allocations[i];
    unsigned need = passes[i].bytes;
    size_t best = blocks.size();
    for (size_t j = 0; j < blocks.size(); j++)
      if (blocks[j].last < a.step && blocks[j].size >= need &&
          (best == blocks.size() || blocks[j].size < blocks[best].size))
        best = j;
    if (best == blocks.size()) {
      blocks.push_back({need, a.last});
      r.bytes += need;
    } else {
      r.barriers.push_back({order[blocks[best].last], i, (unsigned)best});
      blocks[best].last = a.last;
    }
    a.block = best;
  }
  return r;
}
} // namespace frame
