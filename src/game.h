#ifndef GAME_H
#define GAME_H

#include <time.h>
#include <stdbool.h>

typedef struct {
    char *text_to_type;
    char *user_input;
    int total_chars;
    time_t start_time;
    time_t end_time;
    bool is_running;
} GameState;

void init_game(GameState *game);
void generate_text(GameState *game);
void start_timing(GameState *game);
void stop_timing(GameState *game);
void update_game_state(GameState *game, char input_char);
int is_game_complete(GameState *game);
void calculate_stats(const GameState *game, double *wpm, double *accuracy);
void cleanup_game(GameState *game);
void handle_character_input(GameState *game, char input);
void handle_backspace(GameState *game);
double calculate_wpm(const GameState *game);
double calculate_accuracy(const GameState *game);
void get_user_input();
double get_time_taken(const GameState *game);

#endif