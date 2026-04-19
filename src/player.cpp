#include "player.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_map>

std::vector<Player> load_players(const std::string& csv_path) {
    std::unordered_map<std::string, Player> player_map;

    std::ifstream file(csv_path);
    if (!file.is_open()) {
        std::cerr << "Failed to open: " << csv_path << "\n";
        return {};
    }

    std::string line;
    std::getline(file, line); // skip header row

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string col;
        std::vector<std::string> cols;

        while (std::getline(ss, col, ',')) {
            cols.push_back(col);
        }

        if (cols.size() < 23) continue;

        std::string name = cols[4];
        std::string date = cols[1];
        std::string team = cols[5];
        double min = cols[8].empty() ? 0.0 : std::stod(cols[8]);
        double pts = cols[9].empty() ? 0.0 : std::stod(cols[9]);
        double reb = cols[21].empty() ? 0.0 : std::stod(cols[21]);
        double ast = cols[22].empty() ? 0.0 : std::stod(cols[22]);

        if (date < "2020-01-01") continue;

        GameLog log{date, pts, reb, ast, min};

        if (player_map.find(name) == player_map.end()) {
            Player p;
            p.first_name = name;
            p.last_name = "";
            player_map[name] = p;
        }

        player_map[name].team = team;
        player_map[name].recent_games.push_back(log);
    }

    std::vector<Player> players;
    for (auto& [name, player] : player_map) {
        players.push_back(player);
    }

    return players;
}
