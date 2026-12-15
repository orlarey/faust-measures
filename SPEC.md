# What is measured, and what compares

## A measure

The time, in nanoseconds per frame, of one program of the basket, compiled by one Faust binary with
its options and generator, in one precision, by one C++ compiler with its options, on one machine,
in one session. A session keeps every round (9 by default); the minimum is the default statistic,
the median the check.

| dimension | recorded as |
| :--- | :--- |
| the Faust binary | its `Source commit:` line, its tree hash (which survives a rebase), its own hash |
| the Faust options | `meta.faust_options` |
| the generator | `cpp` or `ocpp` |
| the precision | `float` (`-single`) or `double` |
| the Faust libraries | `meta.provenance.libraries`: their commit and local changes; every series of a session compiles with the same libraries |
| the C++ compiler and its options | `meta.cxx`, `meta.flags` |
| the machine | `meta.machine`, the host's provenance |
| the session | the directory name: the date and hour (UTC) of its start, the machine, the C++ compiler, a name |
| the basket | its name (`meta.basket`: `basket`, `basket-lang`), its file and the hash of every program; an entry `prog:PATH` is a path in the Faust tree, `local:PATH` a path in this repository |

**The generated code.** A Faust binary is built on each machine, by that machine's C++ compiler
and against its libm. The same commit may then generate slightly different code from one machine
to the next: the order of some operands, a constant folded at compilation that differs in its last
bit. Every session records the hash of the code generated for every program and series
(`meta.provenance.code`), so that a difference shows: two machines compare the same commits, not
always the same code. The basket records the hash of every program and of the `.lib` files beside
it (`meta.provenance.basket.imports`), which its imports find before the libraries.

A **series** is the measures of every program of the basket that share all the other dimensions.
Comparing two branches, two options, two C++ compilers, or one branch at two dates, is always
comparing two series.

## What a measure computes

A time says nothing of a program that computes something else, or nothing. Before any timing, every
variant of a session (a program, a Faust binary with its options, a generator, a precision, a C++
compiler with its options) is checked: its code is generated again with the harness
`tools/check_arch.cpp`, which sets the program as `cpu_arch.cpp` does (the sample rate, every widget
at its default, the buttons pressed, the soundfiles loaded, LCG noise on the inputs) in a fresh
instance; compiled with the same C++ options, it computes one second (48000 frames), and the frames
are compared with those of the reference of the same precision:

| verdict | the variant |
| :--- | :--- |
| `identical` | the same frames, to the bit |
| `close` | its largest error at most 60 dB under the peak of the reference (`--check-db`); in single precision, also a variant at most 6 dB less accurate than the reference in single precision, both measured against the reference in double precision |
| `divergent` | above, or another number of outputs |
| `nonfinite` | a NaN or an infinity where the reference has none |
| `failed` | not built, or not run |

The second rule of `close` is the one of a program that single precision makes sensitive to every
rounding, a physical model or a chaotic reverb: under two C++ options or two orders of operations,
the same program drifts away from itself in single precision, as far as the reference drifts from
its own computation in double precision. The first frame whose error passes the threshold (the
onset) is recorded too: an early onset is a different computation, a late one after a long
agreement a drift.

A session records the verdicts (`check` in `results.json`: the verdict, the largest error in dB
under the peak of the reference, the onset) and the threshold (`meta.check`). The report marks
`!` a measure whose variant is `divergent`, `nonfinite` or `failed`, and `?` a time below 1/5 or
above 5 times the reference, a gap that a change of the code rarely explains; the table gives the
verdict and the error of every row (`check`, `check_db`, empty for a session made before the
check); the site rings a mark whose variant computes something else.

## What compares

1. **Within a session**: any two series. Their rounds are alternated, the machine is the same,
   the ratio is the most reliable one.
2. **Across sessions, on one machine**: only through a series measured in both, the reference.
   Every time is first divided by the reference of its own session. On the machines of the first
   sessions, with nothing else running, the same binaries measured a day apart moved by about 0.2 %
   in geometric mean, and up to a few percent on single programs.
   A cloud machine is a kind of machine, not one machine: its host may change between two sessions,
   and two of its sessions compare less well than two sessions of one physical machine.
3. **Across machines**: two ways, which answer two questions. Divided each by its own reference,
   two machines compare in gain over that reference (which version gains more, here or there).
   Divided both by the same nanoseconds, the reference of one compiler of one machine, they compare
   in absolute time (which machine and compiler run the program faster).

## Repetitions

A session repeats an earlier one when both have the same machine, C++ compiler and options,
libraries, basket and versions, and the same generated code for every variant
(`meta.provenance.code`), whatever the commits: master-dev may move without changing the code of
the basket. `table.py` finds repetitions by these hashes and marks every row of a repetition with the
session it repeats (`repeats`). A repetition is not a new comparison: it joins the campaign of the
session it repeats, and its gaps to that session measure the reproducibility of the measure. One
program whose code differs makes the session a measure of its own.

## The reference of a session

Every session so far measures master-dev, `R`, in cpp and in ocpp, besides the versions it compares.
Since master-dev holds the certification branch, `R` is compiled under the same execution contract as
the versions (`--contract`: no `-ffast-math`, `-ffp-contract=fast`, denormals flushed to zero); the
sessions measured before compiled it with `-ffast-math`. `meta.flags.ref` records which, and two
sessions whose reference was compiled differently never share a campaign.
The site groups the sessions in campaigns: one master-dev commit, one commit of the libraries, one
basket and one set of compared versions, one session per C++ compiler; two sessions compiled with other libraries
never share a centre. It centres every program on the geometric mean of the chosen reference in cpp
and ocpp: of each compiler, of each machine, or of one compiler for every column. The centre of one
compiler can be locked: its nanoseconds stay the unit when the campaign changes, and a measure pinned
in one campaign is placed in another at its time divided by that unit.

To be decided: a fixed standard, one Faust binary built from a tag and measured in every session
whatever it compares, so that sessions far apart in time compare through it even when master-dev has
moved.
