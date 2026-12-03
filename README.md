# cs355-snakegame
Snake Game "Grand Theft Apple" Project for class cs355 


## Requirements
- Ubuntu Linux (20.04 or newer) or Github Codespaces
- `gcc`, `make` and the ncurses development library

## Setup

### Ubuntu

Install the compiler and ncurses:

```bash
sudo apt update
sudo apt install -y build-essential libncurses-dev
```

Then get the code:

Clone the repo 
```bash
git clone https://github.com/TotallyTaku/cs354-snakegame.git
cd cs355-snakegame
```

### GitHub Codespaces

1. On the repo page, click **Code -> Codespaces -> Create codespace on main**
2. In the codespace terminal, install ncurses (once per codespace):

```bash
sudo apt-get update
sudo apt-get install -y libncurses-dev
```
## Build and run

```bash
make          # build
make run      # play on the standard board
make large    # play on the large board
make classic  # Classic snake (apple stationary) 
make clean    # delete compiled files
```

OR run the program directly: `./game` or `./game large`.

## Controls
| Key | Action |
|---|---|
| Arrow keys / WASD | Move |
| `q` | Quit |

## Troubleshooting

- **"Terminal too small"** make the window bigger OR zoom out (`CTRL -`)

- **The apple shows as a box, `?`, or looks misaligned**: your terminal font
  can't draw the 🍎 emoji. First try `export LANG=C.UTF-8` and run again.
  If that doesn't fix it, build the ASCII version instead:
```bash
  make clean && make ASCII=1
```
- **`fatal error: ncurses.h: No such file or directory`** or
  **`cannot find -lncursesw`**: the ncurses library isn't installed. Run the
  install command from Setup.