# Python Modules

When you close the Python **interpreter** (the program that runs Python code line by line), everything you defined in it is lost. To keep code, you save it in a file and run that file. This file is called a **script**. As programs grow, it helps to split code across several files and to reuse useful functions in different programs without copying them.

A **module** is a Python file (ending in `.py`) that contains definitions such as functions and variables. Its file name, without `.py`, is the module name. Inside a module, that name is stored in the special variable `__name__`. Other files can **import** a module to use what it defines.

```python
# fibo.py - a module for Fibonacci numbers

def fib(n):
    """Print the Fibonacci series up to n."""
    a, b = 0, 1
    while a < n:
        print(a, end=' ')
        a, b = b, a + b
    print()

def fib2(n):
    """Return the Fibonacci series up to n as a list."""
    result = []
    a, b = 0, 1
    while a < n:
        result.append(a)
        a, b = b, a + b
    return result
```

## Importing a Module

A **namespace** is the set of names, such as variables and functions, that are visible at a given point in a program. `import fibo` adds only the name `fibo` to the current namespace, so its functions are accessed with dot notation. Each module has its own private namespace. This means its global variables cannot clash with the global variables of the code that imports it.

Python offers several forms of import:

```python
import fibo                          # access as fibo.fib(1000)
from fibo import fib, fib2           # access directly as fib(500); 'fibo' itself is not defined
from fibo import *                   # imports all names not starting with an underscore
import fibo as fib                   # module is available under the name 'fib'
from fibo import fib as fibonacci    # function is available under the name 'fibonacci'
```

Avoid `from module import *` outside quick interactive sessions. It brings an unknown set of names into your code, can silently overwrite your own definitions and makes code harder to read. Placing all imports at the top of a file is customary but not required.

A module can also contain plain statements that run outside any function. These statements set up the module and run only the first time it is imported. Python imports each module only once per session. If you edit a module, restart the interpreter or reload it:

```python
import importlib
importlib.reload(fibo)
```

Newer Python versions also support a **lazy import**. It delays loading a module until one of its names is first used. Lazy imports are only allowed at the top level of a module and not inside `try`/`except`/`finally` blocks.

```python
lazy import fibo
fibo.fib(10)   # the module is loaded here, on first use
```

## Running a Module as a Script

A module can also be run directly from the command line. In that case, its `__name__` is set to `"__main__"` instead of the module name. Checking this value lets one file work both as an importable module and as a standalone program. The check is commonly used to add a command-line interface or to run tests.

```python
# at the end of fibo.py
if __name__ == "__main__":
    import sys
    fib(int(sys.argv[1]))   # sys.argv holds the command-line arguments
```

```bash
python fibo.py 50
# 0 1 1 2 3 5 8 13 21 34
```

When the file is imported instead of run directly, the code in this block does not execute.

## Where Python Looks for Modules

When you import a module named `spam`, Python first checks its **built-in modules**, which are compiled into the interpreter itself. If it finds no match, it searches for `spam.py` in the directories listed in **`sys.path`**. This list is built from three sources, in this order:

1. The directory of the script being run, or the current directory if no script is given.
2. **`PYTHONPATH`**, an environment variable containing a list of directories.
3. The installation default, which includes **`site-packages`**, the folder where third-party libraries are installed.

Because the script's own directory comes first, a local file can accidentally **shadow** (hide) a standard library module with the same name. For example, a file named `random.py` in your project would be imported instead of Python's own `random` module. Programs can modify `sys.path` at runtime with normal list operations.

## Compiled Files and Caching

To load modules faster, Python stores a compiled version of each one in a **`__pycache__`** folder. These files are named like `spam.cpython-33.pyc`, where the tag records the Python version. A **`.pyc` file** contains **bytecode**, an intermediate form of the code that Python can execute without parsing the source again. Python recompiles a module automatically when its source file is newer than the cached version. The compiled files are platform-independent.

Cached `.pyc` files only make loading faster. The program itself does not run faster. The `-O` command-line option removes `assert` statements, and `-OO` also removes docstrings, which makes the compiled files smaller. The `compileall` module can pre-compile every module in a directory.

## Standard Modules and dir()

Python ships with a **standard library** of ready-made modules. Some are built into the interpreter, and some depend on the platform (for example, `winreg` exists only on Windows). The **`sys`** module is always available. It provides values such as `sys.path` and the interactive prompt strings `sys.ps1` and `sys.ps2`.

The built-in function **`dir()`** returns a sorted list of the names a module defines. Called without arguments, it lists the names defined in your current session. It does not list built-in functions such as `print` or `len`. To see those, use `dir()` on the `builtins` module.

```python
import fibo, sys
dir(fibo)          # ['__name__', 'fib', 'fib2']
dir()              # names in the current session

import builtins
dir(builtins)      # built-in functions, exceptions and constants
```

## Packages

A **package** is a folder of modules that is organized as a hierarchy and accessed with **dotted module names**. For example, `sound.effects.echo` is the `echo` module inside the `effects` subpackage of the `sound` package. Packages let large projects, and different library authors, reuse module names without conflicts.

A folder becomes a regular package when it contains an **`__init__.py`** file. This file can be empty, or it can contain setup code for the package. Advanced **namespace packages** are an exception and do not need this file.

```text
sound/                  Top-level package
    __init__.py
    formats/            Subpackage for file format conversion
        __init__.py
        wavread.py
        wavwrite.py
    effects/            Subpackage for sound effects
        __init__.py
        echo.py
        surround.py
        reverse.py
    filters/            Subpackage for filters
        __init__.py
        equalizer.py
        vocoder.py
```

Modules inside a package can be imported at different levels:

```python
import sound.effects.echo                 # use the full name: sound.effects.echo.echofilter(...)
from sound.effects import echo            # use: echo.echofilter(...)
from sound.effects.echo import echofilter # use: echofilter(...)
```

With `from package import item`, the item can be a submodule or any name defined in the package, such as a function, class or variable. If Python finds no such name, it raises an `ImportError`. With `import a.b.c`, every part except the last must be a package, and the last part must be a module or a package, not a function or class.

## Importing * from a Package

Python cannot reliably find every submodule on disk, and importing a submodule could have side effects. For these reasons, `from package import *` does not import all submodules automatically. Instead, the package author can define a list named **`__all__`** in `__init__.py`. This list states exactly which names `import *` should load.

```python
# sound/effects/__init__.py
__all__ = ["echo", "surround", "reverse"]
```

Names defined in `__init__.py` take priority over submodules with the same name. If `__init__.py` defines a function called `reverse`, `import *` imports that function instead of the `reverse.py` submodule. If `__all__` is not defined, `import *` imports only the names defined in `__init__.py` and any submodules that were already loaded earlier. Avoid `import *` in production code. Importing a specific submodule with `from package import submodule` is the recommended style.

## Imports Within a Package

Modules inside a package can import each other in two ways. An **absolute import** uses the full path from the top-level package. A **relative import** uses leading dots to start from the current location. One dot means the current package, and two dots mean the parent package.

```python
# inside sound/effects/surround.py
from sound.effects import echo     # absolute import
from . import echo                 # relative: same package
from .. import formats             # relative: parent package
from ..filters import equalizer    # relative: sibling subpackage
```

Relative imports are resolved from the current module's package name. The **main module** (the file you run directly) has no package. For this reason, a file meant to be run as the main program must always use absolute imports.

---

*Based on official Python documentation article [Modules](https://docs.python.org/3/tutorial/modules.html)*
