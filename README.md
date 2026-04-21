# Snake Game (raylib)

Quick commands:

- Build:

```bash
make
```

- Build & run (foreground):

```bash
make run
```

- Watch for changes and auto-rebuild+run (requires `entr` or `fswatch`):

```bash
./watch.sh
# or with entr directly:
# ls snakegame.cpp | entr -r make run
```

- Make the watcher executable (first time):

```bash
chmod +x watch.sh
```

Notes:
- The Makefile uses raylib from Homebrew at `/opt/homebrew/opt/raylib`.
- If you need debugging with VS Code, I can add a `launch.json` for lldb/clang.
