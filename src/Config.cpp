#include "Config.h"
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <iostream>

Config Config::LoadFromFile(const std::string& path) {
    Config config;
    std::unordered_map<std::string, double> values;

    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "[Error] Could not open config file: " << path << std::endl;
        return config;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        std::string key, value;
        if (std::getline(iss, key, '=') && std::getline(iss, value)) {
            // Trim whitespace
            key.erase(0, key.find_first_not_of(" \t\r\n"));
            key.erase(key.find_last_not_of(" \t\r\n") + 1);
            value.erase(0, value.find_first_not_of(" \t\r\n"));
            value.erase(value.find_last_not_of(" \t\r\n") + 1);
            values[key] = std::stod(value);
        }
    }

    config.max_iterations = (int)values["MAX_ITERATIONS"];
    config.tolerance = values["TOLERANCE"];

    config.feed_stream = {values["FEED_PAL"], values["FEED_GOR"], values["FEED_WASTE"]};
    config.rate_constants = {values["RATE_PAL"], values["RATE_GOR"], values["RATE_WASTE"]};

    config.reward_matrix = {{
        {values["REWARD_PAL_PAL"], values["REWARD_PAL_GOR"], values["REWARD_PAL_WASTE"]},
        {values["REWARD_GOR_PAL"], values["REWARD_GOR_GOR"], values["REWARD_GOR_WASTE"]},
        {values["REWARD_TAIL_ALL"], values["REWARD_TAIL_ALL"], values["REWARD_TAIL_ALL"]}
    }};

    config.penalty_non_converge = values["PENALTY_NON_CONVERGE"];
    config.penalty_flow_mismatch = values["PENALTY_FLOW_MISMATCH"];

    return config;
}