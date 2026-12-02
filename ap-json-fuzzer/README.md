# ArduPilot AP_JSON fuzzer

This AFL++ harness fuzzes ArduPilot's `AP_JSON::parse()` with each test case
treated as a complete JSON document. For accepted documents, it recursively
walks arrays and objects, performs safe missing-key/index lookups, and calls
the value accessors and serializer.

The production parser is compiled directly from the adjacent `../ardupilot`
checkout. `compat/` and `filesystem_stub.cpp` only supply the small platform
interfaces required to link the unused `AP_JSON::load_json()` function; they do
not replace any parsing code.

```sh
make
make run
make asan
make triage
```

The included corpus covers nested collections, valid escapes and Unicode
surrogate pairs, exact-number syntax, and malformed syntax. The parser source
under test remains `../ardupilot/libraries/AP_JSON/AP_JSON.cpp`.
