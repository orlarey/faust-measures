The hardware counters of every binary of this session, in `counters.tsv`: per frame, the cycles and the
instructions, and the share of the operations that come from the x86 decoder instead of the op cache
(`perf stat -e cycles:u,instructions:u,de_src_op_disp.op_cache:u,de_src_op_disp.x86_decoder:u`, core 2, the
best of three runs, the 200 ms spin of the harness off by `FLASH_SPIN_MS=0`). Variants: `R` is master-dev in
cpp, `md-ocpp` master-dev in ocpp, `mde`, `cut` and `spectral` the versions; `f` single, `d` double precision.

- No program of this session leaves the op cache.
- `filter_bank` in ocpp double precision takes 1.04 of the time of master-dev in ocpp: other signs in its sums.
