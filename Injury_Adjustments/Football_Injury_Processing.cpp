#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
#include <vector>
#include <iomanip>

using namespace std;

// Convert status letter to multiplier
double getStatusMultiplier(char status) {
    switch(status) {
        case 'I': // Injured Reserve
        case 'O': // Out
            return 1.0;
        case 'D': // Doubtful
            return 0.75;
        case 'Q': // Questionable
            return 0.50;
        case 'P': // Probable
            return 0.25;
        default:
            return 0.0;
    }
}

int main() {
    ifstream file("injuries");
    string line;
    
    if (!file.is_open()) {
        cout << "Error: Could not open file 'injuries'" << endl;
        return 1;
    }
    getline(file, line);

    map<string, vector<double>> teamWeeklyTotals;
    
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        stringstream ss(line);
        string token;
        vector<string> row;

        while (getline(ss, token, '\t')) {
            row.push_back(token);
        }
        if (row.size() < 2) continue;
        
        string team = row[0];
        double calcValue = 0.0;

        try {
            calcValue = stod(row[row.size() - 1]);
        } catch (...) {
            continue;
        }
        
        int weekStartIndex = 4;
        int numWeeks = 18;
        
        if (teamWeeklyTotals.find(team) == teamWeeklyTotals.end()) {
            teamWeeklyTotals[team] = vector<double>(numWeeks, 0.0);
        }
        
        // Add values to each week based on status
        for (int week = 0; week < numWeeks; week++) {
            int colIndex = weekStartIndex + week;
            if (colIndex < row.size()) {
                string status = row[colIndex];
                if (!status.empty() && status != "/" && status != "-") {
                    char statusChar = status[0];
                    double multiplier = getStatusMultiplier(statusChar);
                    teamWeeklyTotals[team][week] += calcValue * multiplier;
                }
            }
        }
    }
    
    file.close();
    
    // Print the injury calculations
    cout << fixed << setprecision(3);
    
    for (const auto& teamData : teamWeeklyTotals) {
        cout << teamData.first << ":" << endl;
        
        const auto& weeklyValues = teamData.second;
        for (int week = 0; week < weeklyValues.size(); week++) {
            if (weeklyValues[week] > 0) {
                cout << "- Week " << (week + 1) << ": " << weeklyValues[week] << endl;
            }
        }
        cout << endl;
    }
    
    return 0;
}