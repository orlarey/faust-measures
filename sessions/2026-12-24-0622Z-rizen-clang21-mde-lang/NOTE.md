The hardware counters of every binary of this session, in `counters.tsv`: per frame, the cycles and the
instructions, and the share of the operations that come from the x86 decoder instead of the op cache
(`perf stat -e cycles:u,instructions:u,de_src_op_disp.op_cache:u,de_src_op_disp.x86_decoder:u`, core 2, the
best of three runs, the 200 ms spin of the harness off by `FLASH_SPIN_MS=0`). Variants: `R` is master-dev in
cpp, `md-ocpp` master-dev in ocpp, `mde`, `cut` and `spectral` the versions; `f` single, `d` double precision.

- `peq10` in ocpp double precision takes 1.10 of the time of master-dev in ocpp, for 1.07 of its instructions.
  The two C++ codes differ by the signs and the order of the terms of one sum, on the recurrence of a filter.
- `filter_bank` takes 1.04 to 1.07 of the time of master-dev, with as many instructions, in cpp double
  precision and in ocpp: other signs in its sums.
- `mixer16_x` is not stable from one run to the next on this machine: its code is the same in every version.
