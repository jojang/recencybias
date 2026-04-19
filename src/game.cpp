#include "game.hpp"
#include <iostream>
#include <random>
#include <algorithm>
#include <iomanip>

static Player pick_random_player(const std::vector<Player>& players) {
    std::random_device rd;
    std::mt19937 rng(rd());
    std::uniform_int_distribution<int> dist(0, players.size() - 1);
    return players[dist(rng)];
}

static void print_games(const std::vector<GameLog>& games) {
    std::cout << "\n";
    std::cout << std::left
              << std::setw(12) << "Date"
              << std::setw(8)  << "PTS"
              << std::setw(8)  << "REB"
              << std::setw(8)  << "AST"
              << std::setw(8)  << "MIN"
              << "\n";
    std::cout << std::string(44, '-') << "\n";

    for (const auto& g : games) {
        std::cout << std::left
                  << std::setw(12) << g.date
                  << std::setw(8)  << g.pts
                  << std::setw(8)  << g.reb
                  << std::setw(8)  << g.ast
                  << std::setw(8)  << g.min
                  << "\n";
    }
    std::cout << "\n";
}

void run_game(const std::vector<Player>& players) {
    Player player = pick_random_player(players);

    // get last 5 games sorted by date descending
    std::vector<GameLog> games = player.recent_games;
    std::sort(games.begin(), games.end(), [](const GameLog& a, const GameLog& b) {
        return a.date > b.date;
    });
    if (games.size() > 5) games.resize(5);

    std::cout << "=== NBA Player Guesser ===\n";
    std::cout << "Team: " << player.team << "\n";
    std::cout << "Who played these last 5 games?\n";
    print_games(games);

    std::string guess;
    std::cout << "Your guess: ";
    std::getline(std::cin, guess);

    // case-insensitive comparison
    std::string guess_lower = guess;
    std::string answer_lower = player.full_name();
    std::transform(guess_lower.begin(), guess_lower.end(), guess_lower.begin(), ::tolower);
    std::transform(answer_lower.begin(), answer_lower.end(), answer_lower.begin(), ::tolower);

    if (guess_lower == answer_lower) {
        std::cout << "Correct! It was " << player.full_name() << " (" << player.team << ")\n";
    } else {
        std::cout << "Wrong! It was " << player.full_name() << " (" << player.team << ")\n";
    }
}
