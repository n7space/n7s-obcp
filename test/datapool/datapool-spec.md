Micropython module shall be named obcdatapool
It shall be implemented using the same patterns as obcpevents
it shall expose the following functions:
-readintparameter(id : uint) : int;
-writeintparameter(id : uint, value : int);
-readfloatparameter(id : uint) : float;
-writefloatparameter(id : uint, value : float);
-readboolparameter(id : uint) : bool;
-writeboolparameter(id : uint, value : bool);
The function implementations shall pass the call to C code, like in the case of obcpevents:
- type, both input and return, shall be converted between C and Python as needed
- obcp_interface folder shall contain header obcpdatapool.h that contains the function declarations
- the function definitions are to be provided by user code
Implementation shall be guarded by the MICROPY_PY_OBCPDATAPOOL define, so that the micropython port can compile both with and without the support for data pool.
datapool folder shall contain tests, written in the same pattern as for obcpevents
- there shall be one test for each function, using built-in interpreter
- there shall be one test that uses readintparameter and writeintparameter to read/write an enumerated value.
- there shall be additional test that uses a mock datapool, with several parameters, int and float, that modifies the initial values and re-uses the computed ones.
- there shall be additional test that uses the precompiled bytecode - use the same pattern as in events.
