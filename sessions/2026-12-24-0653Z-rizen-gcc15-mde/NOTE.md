The hardware counters of every binary of this session, in `counters.tsv`: per frame, the cycles and the
instructions, and the share of the operations that come from the x86 decoder instead of the op cache
(`perf stat -e cycles:u,instructions:u,de_src_op_disp.op_cache:u,de_src_op_disp.x86_decoder:u`, core 2, the
best of three runs, the 200 ms spin of the harness off by `FLASH_SPIN_MS=0`). Variants: `R` is master-dev in
cpp, `md-ocpp` master-dev in ocpp, `mde`, `cut` and `spectral` the versions; `f` single, `d` double precision.

- `2dKirchhoffThinPlate` in ocpp double precision, master-dev included, leaves the op cache: 0.93 of its
  operations come from the decoder, and it takes 1.91 of the time of the reference for as many instructions.
  In cpp single precision it is the reference that leaves the op cache (0.92).
