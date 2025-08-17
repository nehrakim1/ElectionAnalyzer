#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include <filesystem>

struct StateData {
    std::string state;
    long long totalVotes;
    double turnout;
};

std::string cleanNumber(const std::string &str) {
    std::string result;
    for (char c : str) {
        if (isdigit(c)) result.push_back(c);
    }
    return result;
}

double cleanPercentage(const std::string &str) {
    std::string num;
    for (char c : str) {
        if (isdigit(c) || c == '.' ) num.push_back(c);
    }
    if (!num.empty()) return std::stod(num);
    return 0.0;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <csv_file>\n";
        return 1;
    }

    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << argv[1] << "\n";
        return 1;
    }

    std::string line;
    std::vector<StateData> states;

    // Skip first junk line if needed
    std::getline(file, line);
    if (line.find("VOTERS") == std::string::npos && line.find("State Name") == std::string::npos) {
        file.clear();
        file.seekg(0);
    }

    // Read header
    std::getline(file, line);

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string cell;
        std::vector<std::string> row;

        while (std::getline(ss, cell, ',')) {
            row.push_back(cell);
        }

        if (row.size() < 7) continue;

        std::string state = row[0];
        std::string totalVotesStr = row[5]; // TOTAL VOTES col
        std::string turnoutStr = row[6];    // VOTER TURN OUT(%) col

        long long votes = 0;
        if (!totalVotesStr.empty()) {
            std::string cleaned = cleanNumber(totalVotesStr);
            if (!cleaned.empty()) votes = std::stoll(cleaned);
        }

        double turnout = cleanPercentage(turnoutStr);

        if (!state.empty() && votes > 0) {
            states.push_back({state, votes, turnout});
        }
    }
    file.close();

    if (states.empty()) {
        std::cerr << "No valid state data found.\n";
        return 1;
    }

    // Sort by votes
    std::sort(states.begin(), states.end(), [](const StateData &a, const StateData &b) {
        return a.totalVotes < b.totalVotes;
    });

    // Find swing pair
    long long minDiff = LLONG_MAX;
    std::pair<StateData, StateData> swingPair;
    for (size_t i = 1; i < states.size(); i++) {
        long long diff = states[i].totalVotes - states[i-1].totalVotes;
        if (diff < minDiff) {
            minDiff = diff;
            swingPair = {states[i-1], states[i]};
        }
    }

    // ===== OUTPUT CSV for Python visualizer =====
    std::filesystem::create_directories("output");
    std::ofstream outcsv("output/analysis_results.csv");
    outcsv << "State,TotalVotes,TopParty,TopPartyVotes,RunnerUpParty,RunnerUpVotes,MarginPercent\n";

    for (auto &s : states) {
        // Placeholders — replace later with actual party data
        outcsv << s.state << ","
               << s.totalVotes << ","
               << "N/A,0,"
               << "N/A,0,"
               << "100.0\n"; // Margin percent dummy
    }
    outcsv.close();

    std::cout << "Saved: output/analysis_results.csv\n";

    // ===== PRINT SUMMARY =====
    std::cout << "\n=== Election Data Summary ===\n";
    std::cout << "Total states processed: " << states.size() << "\n\n";

    std::cout << "Swing State Candidates (closest votes):\n";
    std::cout << swingPair.first.state << " (" << swingPair.first.totalVotes << " votes) & "
              << swingPair.second.state << " (" << swingPair.second.totalVotes << " votes)\n";
    std::cout << "Vote difference: " << minDiff << "\n\n";

    std::cout << "Top 5 States by Voter Turnout:\n";
    std::sort(states.begin(), states.end(), [](const StateData &a, const StateData &b) {
        return a.turnout > b.turnout;
    });
    for (size_t i = 0; i < std::min((size_t)5, states.size()); i++) {
        std::cout << i+1 << ". " << states[i].state
                  << " - " << states[i].turnout << "% turnout\n";
    }

    return 0;
}
