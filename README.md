# Create         [![CMake](https://img.shields.io/github/actions/workflow/status/kiddersmxj/create/cmake.yml?style=for-the-badge)](https://github.com/kiddersmxj/create/actions/workflows/cmake.yml)

Small script to make creating/adding to projects easy!


## Install

```
./install.sh
```

Copies the file standards to `~/.cache/create/filestandards` and installs the
binary to `/usr/local/bin` (asks for sudo).

## New project

```
create -c -t blank|cpp -n NAME [-d DIR] [--no-github] [--no-ccorral] [--colour COLOUR]
```

Makes `~/devel/NAME` (or `DIR/NAME` with `-d`), commits it on `main`, and by default creates the private
repo `kiddersmxj/NAME` with `gh` and pushes to it as `origin`.

- `blank`: README, .gitignore, MIT LICENSE.
- `cpp`: the CMake skeleton from the file standards (main, config, install.sh,
  CI workflow, README, LICENSE).
- `-d DIR`: the folder to make it in. Relative paths are from the current
  directory; missing folders are made.
- `--no-github`: local repo only.
- `--no-ccorral`: no `.ccorral` file. Otherwise one is written and gitignored.
- `--colour`: red green yellow blue purple cyan orange pink, or none.

NAME must match `^[A-Za-z0-9][A-Za-z0-9._-]*$`. Nothing is created if the
directory already exists or (unless `--no-github`) the GitHub repo does.

Errors go to stderr as one line with a non-zero exit. On success the last line
of stdout is the absolute project path. If a step fails before GitHub is
touched the half-made directory is removed; if `gh repo create` fails the local
project is left in place.

Environment: `CREATE_BASE` replaces `~/devel` when `-d` is not given; `CREATE_FILESTANDARDS` replaces
the cached file standards (for testing a build before installing).
