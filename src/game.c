#define _POSIX_C_SOURCE 200809L
#include "game.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdio.h>
#include <sys/time.h>

// Custom strdup implementation
char* my_strdup(const char* s) {
    if (s == NULL) return NULL;
    size_t len = strlen(s) + 1;
    char* d = malloc(len);
    if (d != NULL) memcpy(d, s, len);
    return d;
}

void init_game(GameState *game) {
    game->user_input = malloc(1000 * sizeof(char));
    game->user_input[0] = '\0';
    game->total_chars = 0;
    game->is_running = true;
    game->text_to_type = NULL;
}

void generate_text(GameState *game) {
    FILE *file = fopen("data/word_lists.txt", "r");
    if (file == NULL) {
        printf("Error opening word-list file!\n");
        //fallback to first line
        game->text_to_type = my_strdup("The quick brown fox jumps over the lazy dog");
        game->total_chars = strlen(game->text_to_type);
        return;
    }

    char line[256];
    int line_count = 0;
    char *lines[100]; // up to 100 lines stored

    // read all lines to memory
    while (fgets(line, sizeof(line), file) != NULL && line_count < 100) {
        line[strcspn(line, "\n")] = 0;
        lines[line_count] = my_strdup(line);
        line_count++;
    }
    fclose(file);

    if (line_count == 0) {
        game->text_to_type = my_strdup("Fallback typing text");
    } else {
        srand(time(NULL));
        int random_index = rand() % line_count;
        game->text_to_type = my_strdup(lines[random_index]);
    }
    
    game->total_chars = strlen(game->text_to_type);

    //free stored lines
    for (int i = 0; i < line_count; i++) {
        free(lines[i]);
    }
}

void start_timing(GameState *game) {
    game->start_time = time(NULL);
}

void stop_timing(GameState *game) {
    game->end_time = time(NULL);
}

double get_time_taken(const GameState *game) {
    return difftime(game->end_time, game->start_time);
}

int is_game_complete(GameState *game) {
    return strlen(game->user_input) >= strlen(game->text_to_type);
}

void calculate_stats(const GameState *game, double *wpm, double *accuracy) {
    *wpm = calculate_wpm(game);
    *accuracy = calculate_accuracy(game);
}

void cleanup_game(GameState *game) {
    free(game->text_to_type);
    free(game->user_input);
}

void handle_character_input(GameState *game, char input) {
    int current_len = strlen(game->user_input);

    if (current_len < game->total_chars) {
        game->user_input[current_len] = input;
        game->user_input[current_len + 1] = '\0';
    }
}

void handle_backspace(GameState *game) {
    int len = strlen(game->user_input);
    if (len > 0) {
        game->user_input[len - 1] = '\0';
    }
}

double calculate_wpm(const GameState *game) {
    double time_taken = get_time_taken(game) / 60.0;
    if (time_taken == 0) return 0;
    
    // Calculate correct chars dynamically for WPM
    int correct_count = 0;
    int typed_chars = strlen(game->user_input);
    for (int i = 0; i < typed_chars; i++) {
        if (game->user_input[i] == game->text_to_type[i]) {
            correct_count++;
        }
    }
    
    return (correct_count / 5.0) / time_taken;
}

double calculate_accuracy(const GameState *game) {
    int typed_chars = strlen(game->user_input);
    if (typed_chars == 0) return 100.0;
    
    int incorrect_count = 0;
    for (int i = 0; i < typed_chars; i++) {
        if (game->user_input[i] != game->text_to_type[i]) {
            incorrect_count++;
        }
    }
    
    return (100 - ((double)incorrect_count / typed_chars));
}
