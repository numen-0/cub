# cub - Compile and Run C Scripts

```
         _-"""""""""-_                     numen-0 
   .--.-'             `-.--.                       
   |  \/               \/  |                       
    \ /  ___       ___  \ /                        
  .-"\(  "_o\ .-. /_o"  )/"-.                      
-/ / \ \     "-_-"     / / \ \---------------.     
(,)(,)(,)\ _.-^"^-._ /(,)(,)(,)               \    
 '  !  "  "--.....--"  !  |  !      ~(,,)(^)>  \   
                          '                     \  
                                                 \ 
```

`cub` bring **C** one step closer to being a scripting language

```c
#!/usr/bin/env cub

#include <stdio.h>

int main(void) {
    puts("Hello, world!");
    return 0;
}
```

```bash
chmod +x hello.c
./hello.c
```

## Features

- Run c files like shell scripts
- Auto-compile and cache executables
- Detects source changes* and recompiles automatically
> Note: it only checks the input file, if a dependency changes it's not
> automatically recompiled
- Works with stdin (`cub -`)
- Supports `#!/usr/bin/env cub` shebangs (your **LSP** may not like that `:3`)
- Force rebuilds, skip caching, pass compiler flags

## Usage

```
cub [cub options] [--] [compiler options] [--] source_file [program args...]
```

### Examples

Some small script examples can be found in [./examples](/examples).

```bash
./hello.c                       # if file has "#!/usr/bin/env cub" and +x
cub hello.c                     # run like any script
cat calc.c | cub - 1 + 1        # read C source from stdin
cub -f hello.c                  # force rebuild
cub -f --- hello.c              # same as -f -- -- hello.c
cub -- -Wall -- fibonacci 20    # pass compiler flags
cub -f -- -Wall -- calc.c 1 + 1 * 20
CC=clang cub -f pi.c 100        # use clang instead of $CC
printf '#include <stdio.h>\nint main(){puts("hi");}' | cub
```

### Options

| Flag               | Description                                            |
|:------------------:|:-------------------------------------------------------|
| `-f`, `--force`    | Force recompilation even if cached binary exists       |
| `-s`, `--skip`     | Don't cache the binary (temporary run)                 |
| `-h`, `--help`     | Show help and exit                                     |


### Environment

| Variable           | Default           | Description                        |
|:------------------:|:-----------------:|:-----------------------------------|
| `CC`               | `gcc`             | C compiler to use                  |
| `XDG_CACHE_HOME`   | `~/.cache/cub`    | Cache directory                    |


## Installation

```bash
curl -sLo /usr/local/bin/cub https://example.com/cub
chmod +x /usr/local/bin/cub
```

## Ideas

- Support `~/.config/cub/config` for default `CC`, `CFLAGS`, etc.
- Colored output and verbose mode.
- Option to embed metadata in comments after the shebang:
```c
#!/bin/env cub
/** cub
 * CC=gcc
 * CFLAGS="-std=c99 -O2"
 */
```

## Notes

- The syntax `#!/bin/env -S cub ...` is not fully suported, *it works until it
doesn't* (also the `-S` flag is a **GNU extension**, so it's not portable):
```bash
# OK ( OuO)b
#!/bin/env -S cub -s            # will never cache the script
#!/bin/env -S cub -f -- -O2 --  # will foce to compile with -O2

# ERR ( ._.)p
#!/bin/env -S cub -f -- -O2 -- hello  # here it will try to run cub "hello"
```

- The value of `argv[0]` is **unpredictable**. It could be possible to alias or
symlink the executable to reflect the original script name, but that would
require changing directories and introduce more undefined behavior, so it’s
left as-is.
> e.g: /home/user/.local/cache/cub/208552/a30731-rock-paper-scissors


## License

All the repo falls under the [MIT License](/LICENSE).

