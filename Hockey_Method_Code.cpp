#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <iomanip>
#include <cmath>

using namespace std;

struct NHLTeam {
    string name;
    double rating;
    array<char, 5> prevGames;
};


void printRatings(const array<NHLTeam, 32>& nhlTeams) {
    cout << "Ratings:" << endl;
    for (const auto& team : nhlTeams) {
        cout << fixed << setprecision(2) << team.rating << " , ";
        if ((&team - &nhlTeams[0] + 1) % 8 == 0)
            cout << endl;
    }
}

void printPrevGames(const array<NHLTeam, 32>& nhlTeams) {
    cout << "Previous Games:" << endl;
    for (int i = 0; i < nhlTeams.size(); ++i) {
        cout << "{'" << nhlTeams[i].prevGames[0] << "', '" << nhlTeams[i].prevGames[1] << "', '"
             << nhlTeams[i].prevGames[2] << "', '" << nhlTeams[i].prevGames[3] << "', '"
             << nhlTeams[i].prevGames[4] << "'}";

        if (i % 4 == 3) {
            cout << " , ";
            if (i != 31)
                cout << endl;
        } else {
            if (i != 31)
                cout << " , ";
        }
    }
    cout << endl;
}


// Update team game history
void updateTeamPrevGames(NHLTeam& team, char finalResult) {
    for (int i = team.prevGames.size() - 1; i > 0; --i) {
        team.prevGames[i] = team.prevGames[i - 1];
    }
    team.prevGames[0] = finalResult;
}

// Update team ratings based on results
void updateTeamRatings(array<NHLTeam, 32>& nhlTeams, const string& homeTeamName, const string& awayTeamName, char finalResultHome, char finalResultAway, char expResultHome, char expResultAway, double ratingDiff) {   
    double factor, bigHomeAdv, smallHomeAdv, updateHome, updateAway;  

    if (finalResultHome == 'D' && finalResultAway == 'D') {
        for (auto& team : nhlTeams) {
            if (team.name == homeTeamName || team.name == awayTeamName) {
                updateTeamPrevGames(team, 'D');
            }
        }
        return;
    }

    int finalValueHome, finalValueAway;
    if ((finalResultHome == 'W' && finalResultAway == 'L') || (finalResultHome == 'w' && finalResultAway == 'l')){
        finalValueHome = 1;
        finalValueAway = 0;
    } else if((finalResultHome == 'L' && finalResultAway == 'W') || (finalResultHome == 'l' && finalResultAway == 'w')){
        finalValueHome = 0;
	    finalValueAway = 1;
    }
    int expValueHome, expValueAway;
    if (expResultHome == 'W' && expResultAway == 'L') {
        expValueHome = 1;
        expValueAway = 0;
    } else if(expResultHome == 'L' && expResultAway == 'W') {
        expValueHome = 0;
	    expValueAway = 1;
    }	

    // X,Y,Z values are placeholders

    bigHomeAdv = X1 * (ratingDiff / 1000);
    smallHomeAdv = X1 / (ratingDiff * 10);
    bigHomeAdv = std::min(X2, bigHomeAdv);	
    smallHomeAdv = std::min(X2, smallHomeAdv);

    if(expValueHome > expValueAway) {
	    if(expValueHome > finalValueHome) {    	   
    	    	factor = (X3 * 2) / ((10 * ratingDiff) + 10);
	        updateAway = X3 + factor + smallHomeAdv;
	        updateHome = -X3 - factor - smallHomeAdv;
	    } else {
	        factor = (X3 * 2) / ((10 * ratingDiff) + 10);
	        updateHome = X3 + factor;
	        updateAway = -X3 - factor;
	    }
    } else if(expValueHome < expValueAway) {
	    if(expValueAway > finalValueAway) {
	        factor = X3 * (ratingDiff / 1000);
	        updateAway = -X3 - factor;
	        updateHome = X3 + factor;
        } else {
		factor = X3 * (ratingDiff / 1000);
	        updateHome = -X3 - factor - bigHomeAdv;
	        updateAway = X3 + factor + bigHomeAdv;
	    }
    }

    if (finalResultHome == 'w' || finalResultAway == 'w'){
        updateHome *= Y;
        updateAway *= Y;
    }

    updateHome = std::max(-Z1, std::min(Z2, updateHome));	
    updateAway = std::max(-Z2, std::min(Z1, updateAway));

    for (auto& teamH : nhlTeams) {
        if (teamH.name == homeTeamName) {
            teamH.rating += updateHome;	
            break;
	    }
    }
    for (auto& teamA : nhlTeams) {
        if (teamA.name == awayTeamName) {
            teamA.rating += updateAway;
            break;
	    }
    }
}


// Calculate team momentum based on results
int calculateMomentum(const NHLTeam& team) {
    int count = 0;
    
    switch(team.prevGames[0]) {
        case 'W':
            count += 3;
            break;
        case 'L':
            count -= 3;
            break;
        case 'w':
            count += 2;
            break;
        case 'l':
            count -= 2;
            break;
        case 'D':
            count += 0;
            break;
        default:
            break;
    }
    
    switch(team.prevGames[1]) {
        case 'W':
            count += 2;
            break;
        case 'L':
            count -= 2;
            break;
        case 'w':
            count += 1;
            break;
        case 'l':
            count -= 1;
            break;
        case 'D':
            count += 0;
            break;
        default:
            break;
    }
    
    for (int i = 2; i <= 4; ++i) {
        switch (team.prevGames[i]) {
            case 'W':
                count += 1;
                break;
            case 'L':
                count -= 1;
                break;
            case 'D':
                count += 0;
                break;
            default:
                break;
        }
    }
    return count;
}


int main() {
    const int numTeams = 32;
    array<NHLTeam, numTeams> nhlTeams;

    string teamNames[] = {
        // ENTER TEAM NAMES
    };

    double initialRatings[] = {
        // ENTER TEAM RATINGS
    };
    array<char, 5> prevGames[] = {
	    // ENTER TEAM MOMENTUM
    };

    for (int i = 0; i < numTeams; ++i) {
        nhlTeams[i].name = teamNames[i];
        nhlTeams[i].rating = initialRatings[i];
        nhlTeams[i].prevGames = prevGames[i];
    }


    ifstream inputFile("prev_games");

    if (!inputFile.is_open()) {
        cerr << "Error: Unable to open file 'prev_games'." << endl;
        return 1;
    }

    // Process each game from the file
    string homeName, awayName, finalResult, expResult;
    while (inputFile >> homeName >> awayName >> finalResult >> expResult) {
       
        char finalResultHome;
        char finalResultAway;
        
        if (finalResult == "H") {
            finalResultHome = 'W';
            finalResultAway = 'L';
        } else if(finalResult == "h") {
            finalResultHome = 'w';
            finalResultAway = 'l';
        } else if(finalResult == "A") {
            finalResultHome = 'L';
            finalResultAway = 'W';
        } else if(finalResult == "a") {
            finalResultHome = 'l';
            finalResultAway = 'w';
        } else if(finalResult == "D") {
            finalResultHome = 'D';
            finalResultAway = 'D';
        }
        
        char expResultHome = (expResult == "W" || expResult == "w") ? 'W' : 'L';
        char expResultAway = (expResult == "W" || expResult == "w") ? 'L' : 'W';
        
        double homeRating = 0.0, awayRating = 0.0;
        for (const auto& team : nhlTeams) {
            if (team.name == homeName) {
                homeRating = team.rating;
            } else if (team.name == awayName) {
                awayRating = team.rating;
            }
        }
        double ratingDiff = abs(homeRating - awayRating);
        
        updateTeamRatings(nhlTeams, homeName, awayName, finalResultHome, finalResultAway, expResultHome, expResultAway, ratingDiff);
        
        int homeTeamIndex = -1, awayTeamIndex = -1;
        for (int i = 0; i < numTeams; ++i) {
            if (nhlTeams[i].name == homeName) {
                homeTeamIndex = i;
                break;
            }
        }

        for (int i = 0; i < numTeams; ++i) {
            if (nhlTeams[i].name == awayName) {
                awayTeamIndex = i;
                break;
            }
        }

        if (homeTeamIndex == -1) {
            cout << "Home team not found." << endl;
            return 1;
        } else if (awayTeamIndex == -1) {
            cout << "Away team not found." << endl;
            return 1;
        }
        
        if (finalResultHome != 'D' && finalResultAway != 'D') {
            updateTeamPrevGames(nhlTeams[homeTeamIndex], finalResultHome);
            updateTeamPrevGames(nhlTeams[awayTeamIndex], finalResultAway);
        }
    }
    inputFile.close();


    cout << "\nUPDATED RATINGS FOR THE NHL\n" << endl;
    for (const auto& team : nhlTeams) {
        cout << team.name << ": " << team.rating << "\t Momentum: " << calculateMomentum(team) << endl;
    }
    cout << "\n\n";
    
    cout << "RATINGS AND PREVIOUS GAMES FOR THE NHL\n" << endl;
    printRatings(nhlTeams);
    printPrevGames(nhlTeams);
    cout << "\n\n";


    ifstream nextGamesFile("next_games");

    if (!nextGamesFile.is_open()) {
        cerr << "Error: Unable to open file 'next_games'." << endl;
        return 1;
    }

    // Calculate win probability for upcoming games
    string homeTeamName, awayTeamName;
    while (nextGamesFile >> homeTeamName >> awayTeamName) {
        double homeRating = 0.0, awayRating = 0.0;
        for (const auto& team : nhlTeams) {
            if (team.name == homeTeamName) {
                homeRating = team.rating;
            } else if (team.name == awayTeamName) {
                awayRating = team.rating;
            }
        }

        double exponent = homeRating - awayRating;
        double power = pow(10, (-exponent / 400));
        double result = 1.0 / (power + 1) * 100;

        cout << fixed << setprecision(1);
        cout << "Probability for " << homeTeamName << ": " << result << "%" << endl;
        cout << "Probability for " << awayTeamName << ": " << (100 - result) << "%\n\n" << endl;
    }
    nextGamesFile.close();

    return 0;
}