// World Series Champions Program.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

const string TEAMS_FILE = "Teams.txt";
const string WINNERS_FILE = "WorldSeriesWinners.txt";

// Function prototypes
void getTeams(const string& filename, vector<string>& teams);
int findWinner(const string& team, const vector<string>& winners);

int main() {
    vector<string> teams;
    vector<string> winners;

    // Load teams and winners
    getTeams(TEAMS_FILE, teams);
    getTeams(WINNERS_FILE, winners);

    // Display list of teams
    cout << "World Series Teams (1903–2012):\n";
    cout << "--------------------------------\n";
    for (const string& team : teams) {
        cout << team << endl;
    }

    // User interaction loop
    string input;
    cout << "\nEnter a team name to see how many times they won (or type 'quit' to exit): ";
    getline(cin, input);

    while (input != "quit") {
        int wins = findWinner(input, winners);

        if (wins > 0) {
            cout << input << " has won the World Series " << wins << " times.\n";
        }
        else {
            cout << input << " is not in the winners list or was misspelled.\n";
        }

        cout << "\nEnter another team name (or 'quit' to exit): ";
        getline(cin, input);
    }

    cout << "Program terminated.\n";
    return 0;
}

// Reads file contents into a vector
void getTeams(const string& filename, vector<string>& teams) {
    ifstream inFile(filename);
    if (!inFile) {
        cerr << "Error: Could not open " << filename << endl;
        exit(1);
    }

    string line;
    while (getline(inFile, line)) {
        if (!line.empty()) {
            teams.push_back(line);
        }
    }

    inFile.close();
}

// Counts how many times a team appears in the winners vector
int findWinner(const string& team, const vector<string>& winners) {
    int count = 0;
    for (const string& winner : winners) {
        if (winner == team) {
            count++;
        }
    }
    return count;
}
