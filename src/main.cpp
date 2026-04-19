#include <iostream>
#include "player.hpp"
#include "game.hpp"

int main() {
    std::string csv_path = "resources/traditional.csv";

    std::cout << "Loading players...\n";
    std::vector<Player> players = load_players(csv_path);

    if (players.empty()) {
        std::cerr << "No players loaded. Check the CSV path.\n";
        return 1;
    }

    std::cout << "Loaded " << players.size() << " players.\n\n";

    run_game(players);

    return 0;
}
