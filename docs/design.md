# Rendering

## Goal

Plan transient memory reuse across a render graph.

## Decision

Topologically schedule passes from resource dependencies, derive each output’s last reader, and reuse the smallest free block that fits a new output. Alias records include the last user of the previous resource and the new writer so a backend can insert a barrier.

## Constraints

One queue, one output per pass and a single compatible memory class. Reuse requires strictly disjoint closed intervals. Returned capacity counts whole blocks and excludes device alignment.

## Verification

Verify that two disjoint lifetimes share capacity and that the allocator reports a barrier. Reject cyclic pass dependencies. Run [the checks](../checks.cpp) with `bash verify.sh`. The optional `bash benchmark.sh` measures the full verification cycle, including tool startup and compilation where applicable.
