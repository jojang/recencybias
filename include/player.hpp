#pragma once
#include <string>
#include <vector>

struct GameLog {
    std::string date;
    double pts;
    double reb;
    double ast;
    double min;
};

struct Player {
    int id;
    std::string first_name;
    std::string last_name;
    std::string position;
    std::string team;
    std::vector<GameLog> recent_games;

    std::string full_name() const {
        return first_name + " " + last_name;
    }
};
