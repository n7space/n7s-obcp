# Scripts

## generate_qstrdefs.py

Generates `qstrdefs.generated.h` for the embedded MicroPython with custom modules.

### Purpose

MicroPython uses "quick strings" (QSTRs) - pre-computed string hashes that optimize string operations. When creating a MicroPython port, you need to generate a `qstrdefs.generated.h` file that includes:
- Standard MicroPython built-in strings
- Custom module names
- Custom function names  
- Support strings for enabled features (e.g., float, complex numbers)

This script automates the generation of this file for the n7s-obcp project with the custom modules:
- `obcpevents` - Event handling module
- `obcpdatapool` - Parameter datapool access module

### Usage

The script is called automatically by the main Makefile before building tests:

```bash
make test
```

Or run it manually:

```bash
python3 scripts/generate_qstrdefs.py
```

The generated file is output to: `src/micropython_embed/genhdr/qstrdefs.generated.h`

### How It Works

1. Defines lists of static QSTRs (must be in a specific order for MicroPython compatibility)
2. Adds custom module and function names to extended QSTR list
3. Computes DJB2 hashes for each string
4. Outputs C header file with QDEF0 and QDEF1 macros
5. Handles special character escaping in identifiers

### Adding New Modules

To add a new MicroPython module:

1. Add the module name to `extended_qstrs` list
2. Add all function names from the module to `extended_qstrs` list
3. Re-run the script
4. Update `src/micropython_embed/genhdr/moduledefs.h` to register the module

Example:
```python
extended_qstrs = [
    ...
    "mynewmodule",           # Module name
    "myfunction",            # Function in module
    ...
]
```

### QSTR Format

Generated lines follow this format:
```c
QDEF0(MP_QSTR_identifier, hash, length, "string")  # Static QSTRs
QDEF1(MP_QSTR_identifier, hash, length, "string")  # Extended QSTRs
```

### Special Cases

- `MP_QSTRnull` - First entry, represents no/invalid QSTR
- `MP_QSTR_` - Empty string, used internally by MicroPython
- Space characters in strings are replaced with `_space_` in identifiers
- Special characters are mapped to descriptive names (e.g., `-` → `_hyphen_`)
