The hardware counters of every binary of this session, in `counters.tsv`: per frame, the cycles and the
instructions, and the share of the operations that come from the x86 decoder instead of the op cache
(`perf stat -e cycles:u,instructions:u,de_src_op_disp.op_cache:u,de_src_op_disp.x86_decoder:u`, core 2, the
best of three runs, the 200 ms spin of the harness off by `FLASH_SPIN_MS=0`). Variants: `R` is master-dev in
cpp, `md-ocpp` master-dev in ocpp, `mde`, `cut` and `spectral` the versions; `f` single, `d` double precision.

- `multibandfilter` in cpp double precision takes 1.27 of the time of master-dev with as many instructions per
  frame (103.2), 33.3 cycles instead of 26.4. The two C++ codes differ by the order of the two products of one
  sum, on the recurrence of a second-order filter.
- `2dKirchhoffThinPlate` in cpp single precision, master-dev included, leaves the op cache: 0.89 of its
  operations come from the decoder. Its ratios in ocpp single precision contain this gain.
