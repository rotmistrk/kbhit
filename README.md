# kbhit - Terminal Key Press Monitor

A simple C++ utility that monitors keyboard input in real-time and displays the hexadecimal, decimal, octal, and printable character representation of each key press.

## Features

- **Non-buffered input**: Immediately captures and displays each key press
- **Raw terminal mode**: Handles all control characters (^C, ^Z, etc.) as normal input
- **Multiple number formats**: Shows hex, decimal, octal, and character representation
- **Configurable exit**: Customizable exit key and consecutive press count
- **Signal handling**: Proper terminal restoration on exit or interruption
- **Command line options**: Full getopt support with long and short options

## Building

### Requirements
- C++11 compatible compiler (g++)
- POSIX-compliant system (Linux, macOS, etc.)
- Standard development tools (make)

### Build Commands

```bash
# Build the program
make

# Build with debug symbols
make debug

# Clean build artifacts
make clean

# Install to ~/bin (default)
make install

# Install to custom directory
make install INSTALL_BIN=/usr/local/bin

# Uninstall
make uninstall

# Show help
make help
```

## Usage

```bash
# Basic usage (exit with 'q' pressed 3 times)
./kbhit

# Custom exit key and count
./kbhit -k x -c 5

# Show help
./kbhit --help

# Show version
./kbhit --version
```

### Command Line Options

- `-k, --exit-key CHAR`: Set the exit key (default: 'q')
- `-c, --exit-count NUM`: Number of consecutive key presses to exit (default: 3)
- `-h, --help`: Show help message
- `-v, --version`: Show version information

## Examples

### Basic Operation
```bash
$ ./kbhit
kbhit - Key press monitor started
Press 'q' 3 times consecutively to exit
All control sequences will be shown as individual characters

Hex: 0x41 Dec:  65 Oct: 0101 Char: 'A'
Hex: 0x03 Dec:   3 Oct: 0003 Char: ETX (^C)
Hex: 0x1B Dec:  27 Oct: 0033 Char: ESC
Hex: 0x5B Dec:  91 Oct: 0133 Char: '['
Hex: 0x41 Dec:  65 Oct: 0101 Char: 'A'
```

### Custom Exit Configuration
```bash
$ ./kbhit --exit-key x --exit-count 2
kbhit - Key press monitor started
Press 'x' 2 times consecutively to exit
All control sequences will be shown as individual characters
```

## Character Display

The program displays each character in four formats:

1. **Hexadecimal**: `0x41` (uppercase, zero-padded)
2. **Decimal**: `65` (right-aligned, 3 digits)
3. **Octal**: `0101` (zero-padded, 4 digits including leading zero)
4. **Character**: Human-readable representation

### Control Characters

Common control characters are displayed with descriptive names:
- `^C` → `ETX (^C)`
- `^Z` → `SUB (^Z)`
- `Tab` → `TAB`
- `Enter` → `CR` or `LF`
- `Escape` → `ESC`
- `Backspace` → `BS`
- `Delete` → `DEL`

## Technical Details

### Terminal Handling
- Switches terminal to raw mode using `tcsetattr()`
- Disables canonical mode, echo, and signal processing
- Restores original terminal settings on exit
- Handles signals (SIGINT, SIGTERM, SIGQUIT) for clean shutdown

### Signal Safety
- Proper signal handling for terminal restoration
- `atexit()` handler ensures cleanup on normal termination
- All control characters are treated as regular input

### Memory and Performance
- Minimal memory footprint
- No dynamic allocation
- Single-character read operations
- Immediate output (no buffering)

## License

BSD 3-Clause License. See the source code for full license text.

## Contributing

This project follows the principle of simplicity - the simplest solution is the best. 
Contributions should maintain this philosophy and avoid unnecessary complexity.

## Platform Support

- Linux (primary)
- macOS
- Other POSIX-compliant systems

Windows support would require significant changes to the terminal handling code.
