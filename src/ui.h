#ifndef UI_H
#define UI_H

// ANSI color codes
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_CYAN    "\033[36m"
#define COLOR_BLUE    "\033[34m"

// Function prototypes
void setup_terminal(void);
void restore_terminal(void);
void clear_screen(void);
void display_typing_interface(const char* text, const char* user_input, double wpm, double accuracy);
void display_results(int total_chars, int correct_chars, double time_taken);
char get_char_input(void);

#endif