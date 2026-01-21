#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "game.h"
#include "ui.h"

void run_tests() {
    printf(COLOR_CYAN "=== RUNNING GAME LOGIC TESTS ===\n\n" COLOR_RESET);
    
    // Test 1: Game initialization
    printf("1. Testing init_game()... ");
    GameState game;
    init_game(&game);
    if (game.user_input != NULL && strlen(game.user_input) == 0) {
        printf(COLOR_GREEN "PASS\n" COLOR_RESET);
    } else {
        printf(COLOR_RED "FAIL\n" COLOR_RESET);
    }
    
    // Test 2: Text generation
    printf("2. Testing generate_text()... ");
    generate_text(&game);
    if (game.text_to_type != NULL && game.total_chars > 0) {
        printf(COLOR_GREEN "PASS (%d chars)\n" COLOR_RESET, game.total_chars);
        printf("   Text: %s\n", game.text_to_type);
    } else {
        printf(COLOR_RED "FAIL\n" COLOR_RESET);
    }
    
    // Test 3: Character input
    printf("3. Testing character input... ");
    if (strlen(game.text_to_type) > 0) {
        char first_char = game.text_to_type[0];
        handle_character_input(&game, first_char);
        if (strlen(game.user_input) == 1) {
            printf(COLOR_GREEN "PASS\n" COLOR_RESET);
        } else {
            printf(COLOR_RED "FAIL\n" COLOR_RESET);
        }
    }
    
    // Test 4: Timing
    printf("4. Testing timing functions... ");
    start_timing(&game);
    sleep(1); // Wait 1 second
    stop_timing(&game);
    double time_taken = get_time_taken(&game);
    if (time_taken >= 1.0 && time_taken <= 1.1) {
        printf(COLOR_GREEN "PASS (%.1f seconds)\n" COLOR_RESET, time_taken);
    } else {
        printf(COLOR_RED "FAIL (%.1f seconds)\n" COLOR_RESET, time_taken);
    }
    
    // Test 5: Statistics calculation
    printf("5. Testing statistics... ");
    double wpm, accuracy;
    calculate_stats(&game, &wpm, &accuracy);
    printf("WPM: %.1f, Accuracy: %.1f%%\n", wpm, accuracy);
    
    // Test 6: Backspace
    printf("6. Testing backspace... ");
    int before_len = strlen(game.user_input);
    handle_backspace(&game);
    if ((int)strlen(game.user_input) == before_len - 1) {
        printf(COLOR_GREEN "PASS\n" COLOR_RESET);
    } else {
        printf(COLOR_RED "FAIL\n" COLOR_RESET);
    }
    
    // Test 7: Game completion
    printf("7. Testing game completion... ");
    // Simulate typing the entire text
    for (int i = 0; i < game.total_chars; i++) {
        handle_character_input(&game, game.text_to_type[i]);
    }
    if (is_game_complete(&game)) {
        printf(COLOR_GREEN "PASS\n" COLOR_RESET);
    } else {
        printf(COLOR_RED "FAIL\n" COLOR_RESET);
    }
    
    printf(COLOR_CYAN "\n=== TESTS COMPLETE ===\n" COLOR_RESET);
    cleanup_game(&game);
    
    printf("\nPress any key to continue...");
    get_char_input();
}

void demo_typing_interface() {
    printf(COLOR_CYAN "\n=== DEMO TYPING INTERFACE ===\n\n" COLOR_RESET);
    
    // Demo the interface with simulated typing
    const char* demo_text = "The quick brown fox jumps over the lazy dog";
    char demo_input[100] = "The quik"; // Intentional mistake
    
    printf("This shows how the interface will look:\n\n");
    display_typing_interface(demo_text, demo_input, 42.5, 85.0);
    
    printf("\n\nPress any key to continue...");
    get_char_input();
}

void run_typing_test() {
    GameState game;
    init_game(&game);
    generate_text(&game);
    
    clear_screen();
    printf(COLOR_CYAN "=== TYPING SPEED TEST ===\n\n" COLOR_RESET);
    printf("Type the text below as fast and accurately as you can!\n\n");
    printf("Text: %s\n\n", game.text_to_type);
    printf(COLOR_YELLOW "Start typing now - timing begins with first keypress!\n" COLOR_RESET);
    
    // Don't start timing yet - wait for first keystroke
    game.start_time = 0; // Indicates timing hasn't started
    
    // Main game loop
    while (!is_game_complete(&game) && game.is_running) {
        double wpm = 0, accuracy = 0;
        
        // Only calculate stats if timing has started
        if (game.start_time != 0) {
            calculate_stats(&game, &wpm, &accuracy);
        }
        
        display_typing_interface(game.text_to_type, game.user_input, wpm, accuracy);
        
        char c = get_char_input();
        
        // Start timing on first keystroke
        if (game.start_time == 0 && (c >= 32 && c <= 126)) {
            start_timing(&game);
        }
        
        if (c == 127 || c == 8) { // Backspace
            handle_backspace(&game);
        } else if (c == 3) { // Ctrl+C to quit
            game.is_running = false;
        } else if (c >= 32 && c <= 126) { // Printable characters
            handle_character_input(&game, c);
        }
    }
    
    // Make sure we stop timing if it was started
    if (game.start_time != 0) {
        stop_timing(&game);
    }
    
    // Calculate final stats
    double wpm, accuracy;
    calculate_stats(&game, &wpm, &accuracy);
    double time_taken = get_time_taken(&game);
    
    clear_screen();
    printf(COLOR_CYAN "=== TEST COMPLETE! ===\n\n" COLOR_RESET);
    printf("Time: %.1f seconds\n", time_taken);
    printf("WPM: %.1f\n", wpm);
    int correct_count = 0;
    int typed_chars = strlen(game.user_input);
    for (int i = 0; i < typed_chars; i++) {
        if (game.user_input[i] == game.text_to_type[i]) {
            correct_count++;
        }
    }
    double acc = (double)(correct_count / game.total_chars) * 100.0;
    printf("Accuracy: %.1f%%\n", acc);
    printf("Correct characters: %d/%d\n\n", correct_count, game.total_chars);

    // grades based off wpm
    if (wpm > 60) printf(COLOR_GREEN "Super fast typing speed, wow!\n" COLOR_RESET);
    else if (wpm > 40) printf(COLOR_GREEN "Good typing speed!\n" COLOR_RESET);
    else if (wpm > 25) printf(COLOR_YELLOW "Average typing speed :)\n" COLOR_RESET);
    else printf(COLOR_CYAN "Keep practicing!\n" COLOR_RESET);

    printf("\nPress any key to return to menu...");
    get_char_input();

    cleanup_game(&game);

}

void display_menu() {
    clear_screen();
    printf(COLOR_CYAN "=== TYPING SPEED GAME ===\n\n" COLOR_RESET);
    printf("1. Start Typing Test\n");
    printf("2. Run Tests\n");
    printf("3. Demo Interface\n");
    printf("4. Exit\n");
    printf("\nChoose option: ");
    fflush(stdout);
}

int main() {
    setup_terminal();
    
    int choice;
    do {
        display_menu();
        
        char input = get_char_input();
        choice = input - '0';
        
        clear_screen();
        printf("Selected: %c\n\n", input);
        
        switch(choice) {
            case 1:
                run_typing_test();
                break;
            case 2:
                run_tests();
                break;
            case 3:
                demo_typing_interface();
                break;
            case 4:
                printf("Thanks for playing!\n");
                break;
            default:
                printf(COLOR_RED "Invalid choice! Press any key..." COLOR_RESET);
                get_char_input();
        }
        
    } while (choice != 4);
    
    restore_terminal();
    return 0;
}