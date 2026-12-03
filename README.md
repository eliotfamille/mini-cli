# mini-cli 📁

A tiny fake file system that lives in your RAM, written in C just for fun.
Nothing touches your disk: close the program and everything vanishes. 💨

## What it can do

| Command | What happens |
|---------|--------------|
| `ls` | Shows folders as `[name]` and files as `name.txt` |
| `mkdir a b c` | Creates one or more folders |
| `touch a b` | Creates one or more files (it asks for one line of content) |
| `cd name` | Goes into a folder |
| `cd ..` | Goes back up |
| `cd` | Teleports you back to the root |
| `search name` | Hunts for a file or folder in the whole tree |
| `exit` | Cleans up and quits |

Names can't be `.` or `..`, and can't contain `/` (sorry, no sneaky tricks).

## Build and run

You need CMake and a C compiler.

```bash
cmake -B build
cmake --build build
./build/mini-cli
```

## Quick demo

```
root/ >mkdir docs
root/ >cd docs
root/docs/ >touch notes
notes
	Content:
hello world
root/docs/ >cd ..
root/ >search notes
root/docs/notes.txt
root/ >exit
```

## How it works

- Folders form a tree: each one knows its parent and keeps a dynamic array of children.
- `search` and `pwd` are recursive.
- Every `malloc` has its `free`. Checked with Valgrind: 0 errors, 0 leaks. ✅

## Project layout

- `Data/data.h`: the `folder` and `text` structs
- `Fonction/`: the commands (`ls`, `cd`, `mkdir`, `touch`, `search`...)
- `Get/`: creating folders and files, reading input
- `main.c`: the prompt loop

## Ideas for later

- `rm` to delete stuff
- `cat` to read a file
- Longer file content (right now it's one line, 255 characters max)
