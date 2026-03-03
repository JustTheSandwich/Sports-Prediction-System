#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

vector<string> split(const string &s, char delimiter) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(s);
    while (getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

// Parse the date range and update the mapping
void parseDateRange(const string &dateRange, int month, map<string, double> &dateValueMap, double value, double &endOfYearTotal) {
    if (dateRange == "...") {
        for (int day = 1; day <= 31; ++day) {
            string date = (month < 10 ? "0" : "") + to_string(month) + "/" + (day < 10 ? "0" : "") + to_string(day);
            dateValueMap[date] += value;
        }
        return;
    }

    vector<string> dates = split(dateRange, '-');
    if (dates.size() != 2) return;

    int startDay, endDay;
    // Parse start days of each month
    if (dates[0] == "...") {
        startDay = 1;
    } else {
        try {
            startDay = stoi(dates[0]);
        } catch (const invalid_argument &e) {
            cerr << "Invalid start day: " << dates[0] << endl;
            return;
        }
    }
    // Parse end days of each month
    if (dates[1] == "x") {
        endDay = 32;
        endOfYearTotal += value;
    } else if (dates[1] == "...") {
        endDay = 32;
    } else {
        try {
            endDay = stoi(dates[1]);
        } catch (const invalid_argument &e) {
            cerr << "Invalid end day: " << dates[1] << endl;
            return;
        }
    }

    // Update the map for each day in the range
    for (int day = startDay; day < endDay; ++day) {
        string date = (month < 10 ? "0" : "") + to_string(month) + "/" + (day < 10 ? "0" : "") + to_string(day);
        dateValueMap[date] += value;
    }
}

// Extract the value from the last column
double extractValue(const string &column) {
    try {
        string cleanedColumn;
        for (char ch : column) {
            if (isdigit(ch) || ch == '.' || ch == '-') {
                cleanedColumn += ch;
            }
        }
        return stod(cleanedColumn);
    } catch (const invalid_argument &e) {
        cerr << "Invalid value: " << column << endl;
        return 0.0;
    }
}

int main() {
    ifstream file("injuries");
    if (!file.is_open()) {
        cerr << "Failed to open file." << endl;
        return 1;
    }

    map<string, map<string, double>> teamDateValueMap;
    map<string, double> teamEndOfYearTotal;
    string line;

    int startMonth = 10;
    int startColumnIndex = 4;

    while (getline(file, line)) {
        vector<string> columns = split(line, '\t');
        if (columns.size() < startColumnIndex + 2) continue;

        string teamName = columns[0];
        double value = extractValue(columns.back());

        // Process the date ranges
        for (size_t i = startColumnIndex; i < columns.size() - 1; ++i) {
            if (columns[i].empty()) continue;

            // Calculate month by column
            int month = startMonth + (i - startColumnIndex);
            if (month > 12) {
                month -= 12;
            }

            vector<string> dateRanges = split(columns[i], ',');
            for (const string &dateRange : dateRanges) {
                parseDateRange(dateRange, month, teamDateValueMap[teamName], value, teamEndOfYearTotal[teamName]);
            }
        }
    }

    // Print results for each team
    for (const auto &teamEntry : teamDateValueMap) {
        const string &teamName = teamEntry.first;
        const auto &dateValueMap = teamEntry.second;
        
        cout << "Team: " << teamName << "\n";
        // Print the date totals for the team
        for (const auto &entry : dateValueMap) {
            cout << "  " << entry.first << " - " << entry.second << "\n";
        }
        // Print the final total for the team
        auto endOfYearIt = teamEndOfYearTotal.find(teamName);
        if (endOfYearIt != teamEndOfYearTotal.end()) {
            cout << "  END OF YEAR TOTAL: " << endOfYearIt->second << "\n\n";
        }
    }

    return 0;
}