/*
 * kbhit - Terminal key press monitor
 * Copyright (c) 2024. All rights reserved.
 * 
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 * 3. Neither the name of the copyright holder nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 * 
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#include <iostream>
#include <iomanip>
#include <termios.h>
#include <unistd.h>
#include <signal.h>
#include <getopt.h>
#include <cstdlib>
#include <cstring>
#include <sysexits.h>

static struct termios original_termios;
static bool terminal_modified = false;

// Restore terminal to original state
void restore_terminal() {
    if (terminal_modified) {
        tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
        terminal_modified = false;
    }
}

// Set terminal to raw mode (non-buffered, no echo)
bool set_raw_mode() {
    if (tcgetattr(STDIN_FILENO, &original_termios) == -1) {
        perror("tcgetattr");
        return false;
    }
    
    struct termios raw = original_termios;
    
    // Disable canonical mode, echo, and signal processing
    raw.c_lflag &= ~(ICANON | ECHO | ISIG);
    // Disable input processing
    raw.c_iflag &= ~(IXON | ICRNL | INPCK | ISTRIP);
    // Disable output processing
    raw.c_oflag &= ~OPOST;
    // Set character size to 8 bits
    raw.c_cflag |= CS8;
    
    // Set minimum characters to read and timeout
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    
    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) == -1) {
        perror("tcsetattr");
        return false;
    }
    
    terminal_modified = true;
    return true;
}

// Signal handler for cleanup
void signal_handler(int sig) {
    (void)sig; // Suppress unused parameter warning
    restore_terminal();
    exit(EX_OK);
}

// Check if character is printable
bool is_printable(unsigned char c) {
    return c >= 32 && c <= 126;
}

// Print character information
void print_char_info(unsigned char c) {
    std::cout << "Hex: 0x" << std::hex << std::uppercase << std::setfill('0') << std::setw(2) << (int)c;
    std::cout << " Dec: " << std::dec << std::setfill(' ') << std::setw(3) << (int)c;
    std::cout << " Oct: 0" << std::oct << std::setfill('0') << std::setw(3) << (int)c;
    std::cout << " Char: ";
    
    if (is_printable(c)) {
        std::cout << "'" << c << "'";
    } else {
        // Show common control characters
        switch (c) {
            case 0: std::cout << "NUL"; break;
            case 1: std::cout << "SOH"; break;
            case 2: std::cout << "STX"; break;
            case 3: std::cout << "ETX (^C)"; break;
            case 4: std::cout << "EOT (^D)"; break;
            case 5: std::cout << "ENQ"; break;
            case 6: std::cout << "ACK"; break;
            case 7: std::cout << "BEL"; break;
            case 8: std::cout << "BS"; break;
            case 9: std::cout << "TAB"; break;
            case 10: std::cout << "LF"; break;
            case 11: std::cout << "VT"; break;
            case 12: std::cout << "FF"; break;
            case 13: std::cout << "CR"; break;
            case 14: std::cout << "SO"; break;
            case 15: std::cout << "SI"; break;
            case 16: std::cout << "DLE"; break;
            case 17: std::cout << "DC1"; break;
            case 18: std::cout << "DC2"; break;
            case 19: std::cout << "DC3"; break;
            case 20: std::cout << "DC4"; break;
            case 21: std::cout << "NAK"; break;
            case 22: std::cout << "SYN"; break;
            case 23: std::cout << "ETB"; break;
            case 24: std::cout << "CAN"; break;
            case 25: std::cout << "EM"; break;
            case 26: std::cout << "SUB (^Z)"; break;
            case 27: std::cout << "ESC"; break;
            case 28: std::cout << "FS"; break;
            case 29: std::cout << "GS"; break;
            case 30: std::cout << "RS"; break;
            case 31: std::cout << "US"; break;
            case 127: std::cout << "DEL"; break;
            default: std::cout << "CTRL"; break;
        }
    }
    std::cout << "\r\n";
}

void print_usage(const char* program_name) {
    std::cout << "Usage: " << program_name << " [OPTIONS]\n";
    std::cout << "Monitor keyboard input and display character codes\n\n";
    std::cout << "Options:\n";
    std::cout << "  -k, --exit-key CHAR    Set exit key (default: 'q')\n";
    std::cout << "  -c, --exit-count NUM   Number of consecutive key presses to exit (default: 3)\n";
    std::cout << "  -h, --help            Show this help message\n";
    std::cout << "  -v, --version         Show version information\n\n";
    std::cout << "Press the exit key " << "NUM" << " times consecutively to quit.\n";
    std::cout << "All control characters (^C, ^Z, etc.) are treated as normal input.\n";
}

void print_version() {
    std::cout << "kbhit version 1.0\n";
    std::cout << "Copyright (c) 2024. All rights reserved.\n";
}

int main(int argc, char* argv[]) {
    char exit_key = 'q';
    int exit_count = 3;
    
    // Command line options
    static struct option long_options[] = {
        {"exit-key",   required_argument, 0, 'k'},
        {"exit-count", required_argument, 0, 'c'},
        {"help",       no_argument,       0, 'h'},
        {"version",    no_argument,       0, 'v'},
        {0, 0, 0, 0}
    };
    
    int opt;
    while ((opt = getopt_long(argc, argv, "k:c:hv", long_options, NULL)) != -1) {
        switch (opt) {
            case 'k':
                if (strlen(optarg) != 1) {
                    std::cerr << "Error: Exit key must be a single character\n";
                    return EX_USAGE;
                }
                exit_key = optarg[0];
                break;
            case 'c':
                exit_count = atoi(optarg);
                if (exit_count <= 0) {
                    std::cerr << "Error: Exit count must be a positive integer\n";
                    return EX_USAGE;
                }
                break;
            case 'h':
                print_usage(argv[0]);
                return EX_OK;
            case 'v':
                print_version();
                return EX_OK;
            case '?':
                std::cerr << "Try '" << argv[0] << " --help' for more information.\n";
                return EX_USAGE;
            default:
                return EX_USAGE;
        }
    }
    
    // Set up signal handlers for cleanup
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    signal(SIGQUIT, signal_handler);
    
    // Set up atexit handler
    atexit(restore_terminal);
    
    // Switch to raw mode
    if (!set_raw_mode()) {
        std::cerr << "Failed to set terminal to raw mode\n";
        return EX_OSERR;
    }
    
    std::cout << "kbhit - Key press monitor started\r\n";
    std::cout << "Press '" << exit_key << "' " << exit_count << " times consecutively to exit\r\n";
    std::cout << "All control sequences will be shown as individual characters\r\n\n";
    
    int consecutive_exit_keys = 0;
    unsigned char c;
    
    while (true) {
        // Read one character
        if (read(STDIN_FILENO, &c, 1) == 1) {
            print_char_info(c);
            
            // Check for exit condition
            if (c == (unsigned char)exit_key) {
                consecutive_exit_keys++;
                if (consecutive_exit_keys >= exit_count) {
                    std::cout << "\r\nExiting...\r\n";
                    break;
                }
            } else {
                consecutive_exit_keys = 0;
            }
        }
    }
    
    restore_terminal();
    return EX_OK;
}
