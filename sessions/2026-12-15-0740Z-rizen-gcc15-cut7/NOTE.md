# Note

The reference R of this session was compiled with `-ffast-math`, the versions under the execution
contract. oneSourceToStereo in single precision is an artefact of that difference: under g++
`-fassociative-math`, the reference never detects the end of its smoothing and never reaches its
settled regime, and runs about 110 times slower (11 ns per frame instead of 0.1 ns). Its ratios in
cpp-f and ocpp-f say nothing of the versions. Since 2026-12-15, `--contract` compiles the reference
under the contract too (campaign cut7-contract).
