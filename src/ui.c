#include "ui.h"
#include <stdio.h>
#include "game.h"
#include <termios.h>
#include <unistd.h>
#include <string.h>

static struct termios original_termios;

void setup_terminal(void) {
    struct termios new_termios;

    tcgetattr(STDIN_FILENO, &original_termios);
    new_termios = original_termios;

    new_termios.c_lflag &= ~(ICANON | ECHO);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
}

void restore_terminal(void) {
    tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
}

void clear_screen(void) {
    printf("\033[2J\033[H");
}

void display_typing_interface(const char* text, const char* user_input, double wpm, double accuracy) {
    clear_screen();

    printf(COLOR_CYAN "=== TYPING SPEED TEST ===\n\n" COLOR_RESET);
    printf("Type the test below:\n\n");

    // display test with color-coded correctness
    for (int i = 0; i < strlen(text); i++) {
        if (i < strlen(user_input)) {
            // User typed a char
            if (user_input[i] == text[i]) {
                printf(COLOR_GREEN "%c" COLOR_RESET, text[i]);
            } else {
                printf(COLOR_RED "%c" COLOR_RESET, text[i]);
            }
            // else if hasnt been typed yet
        } else {
            printf("%c", text[i]);
        }
    }

    // show user's current input and stats
    printf("\n\n" COLOR_YELLOW "Your input: " COLOR_RESET "%s", user_input);

    // show cursor position
    int remaining = strlen(text) - strlen(user_input);
    printf("\n" COLOR_BLUE "Characters remaining: %d" COLOR_RESET, remaining);

    if (wpm > 0) { 
    printf("\n" COLOR_CYAN "Live WPM: %.1f | Accuracy: %.1f" COLOR_RESET, wpm, accuracy);
    }

    printf("\n\nPress Ctrl+C to quit!\n");
}

void display_results(int total_chars, int correct_chars, double time_taken) {
    clear_screen();

    printf(COLOR_CYAN "=== Results ===" COLOR_RESET);

    double wpm = (correct_chars / 5.0) / (time_taken / 60.0);
    double accuracy = (double)correct_chars / total_chars * 100.0;

    printf(COLOR_GREEN "Time: %.1f seconds\n" COLOR_RESET, time_taken);
    printf(COLOR_GREEN "WPM: %.1f\n" COLOR_RESET, wpm);
    printf(COLOR_GREEN "Accuracy: %.1f%%\n" COLOR_RESET, accuracy);
    printf(COLOR_GREEN "Correct characters: %d/%d\n" COLOR_RESET, correct_chars, total_chars);
    
    printf("\n" COLOR_YELLOW "Press any key to continue..." COLOR_RESET);
}

char get_char_input(void) {
    char c;
    read(STDIN_FILENO, &c, 1);
    return c;
}