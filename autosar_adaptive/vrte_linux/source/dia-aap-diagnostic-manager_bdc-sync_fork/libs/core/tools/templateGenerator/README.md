# Diagnose Plugin/Adapter Generator #

# Dependencies #

## CMD Version ##
- Python3 (tested with Python3.6 + Python3.7)

## GUI Version ##
- Python3 (tested with Python3.6 + Python3.7)
- TKinter

# Utilization CMD Version #
The CMD Version just needs a Type and a Name, all dependencies are queried at runtime.

To generate a Custom Plugin called Foo:
```bash
python3 generator.py -t Plugin -n Foo -c Custom
```

To generate a Core Plugin called Foo:
```bash
python3 generator.py -t Plugin -n Foo -c Core
```

To generate an Custom Adapter called Foo:
```bash
python3 generator.py -t Adapter -n Foo -c Custom
```

To generate an Core Adapter called Foo:
```bash
python3 generator.py -t Adapter -n Foo -c Core
```


Showing help menu:
```bash
python3 generator.py -h
```

# Utilization GUI Version #
To use the GUI version, execute:
```bash
python3 generatorGUI.py
```

# OPL #