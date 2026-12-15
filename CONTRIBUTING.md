# Contributing

Run `bash verify.sh` before proposing changes. Include a minimal reproducer for each behavioral fix. Update [checks.cpp](checks.cpp) and describe the effect on memory use and running time.

One queue, one output per pass and a single compatible memory class. Reuse requires strictly disjoint closed intervals. Returned capacity counts whole blocks and excludes device alignment.
