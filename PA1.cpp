#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include "PA1.h"
using namespace std;

static inline void trim_inplace(std::string &s) {
    const char* whitespace = " \t\r\n";
    size_t start = s.find_first_not_of(whitespace);
    if (start == std::string::npos) {
        s.clear();
        return;
    }
    size_t end = s.find_last_not_of(whitespace);
    s = s.substr(start, end - start + 1);
}

struct Player {
    string name;
    int score;
};

void loadLeaderboard(vector<Player>& leaderboard) {
    std::ifstream file("leaderboard.csv");
    leaderboard.clear();
    if (!file.is_open()) return;
    
    std::string line;
    while(std::getline(file, line)) {
        if (line.empty()) continue;

        size_t commaPos = line.find(',');
        if (commaPos == std::string::npos) continue;
        std::string name = line.substr(0, commaPos);
        std::string scoreStr = line.substr(commaPos + 1);
        trim_inplace(name);
        trim_inplace(scoreStr);

        int score = 0;
        try {
            if (!scoreStr.empty()) score = std::stoi(scoreStr);
            } catch (...) {
        score = 0;
            }
            leaderboard.push_back({name, score});
    }
    file.close();

   std::sort(leaderboard.begin(), leaderboard.end(), [](const Player& a, const Player& b){
        return a.score > b.score;
    });
    if (leaderboard.size() > 3) leaderboard.resize(3);

}

void saveLeaderboard(const vector<Player>& leaderboard) {
    std::ofstream file("leaderboard.csv", std::ios::trunc);
    if (!file.is_open()) return;
    for (const auto& p : leaderboard) {
        file << p.name << "," << p.score << "\n";
    }
    file.close();
}

void updateLeaderboard(vector<Player>& leaderboard, string name, int score) {
    auto it = find_if(leaderboard.begin(), leaderboard.end(), [&](const Player& p){
        return p.name == name;
    });

    if (it != leaderboard.end()) {
        if (score > it->score) it->score = score; 
    } else {
        leaderboard.push_back({name, score});
    }

    std::sort(leaderboard.begin(), leaderboard.end(), [](const Player& a, const Player& b){
        return a.score > b.score;
    });
    if (leaderboard.size() > 3) leaderboard.resize(3);
}

void showLeaderboard(const vector<Player>& leaderboard) {
    std::cout << "\n=== Leaderboard ===\n";
    for (size_t i = 0; i < leaderboard.size(); i++) {
        std::cout << i+1 << ". " << leaderboard[i].name << " - " << leaderboard[i].score << endl;
    }
    if (leaderboard.empty()) std::cout << "No entries yet.\n";
    std::cout << "===================\n\n";
}

int main() {
    QuestionBank qb;
    vector<Player> leaderboard;
    loadLeaderboard(leaderboard);

    int choice;
    bool running = true;

    while (running) {
        cout << "\n====== Main Menu ======\n";
        cout << "1. View rules\n";
        cout << "2. Play a new game\n";
        cout << "3. Add a command\n";
        cout << "4. Remove a command\n";
        cout << "5. Display all commands\n";
        cout << "6. Show leaderboard\n";
        cout << "7. Save and exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                cout << "\n=== Rules ===\n";
                cout << "You will be presented with 20 multiple-choice questions.\n";
                cout << "Type 'A', 'B', or 'C' for your answer.\n";
                cout << "Your score will be tracked, and the leaderboard stores the top 3 scores.\n";
                cout << "==============\n\n";
                break;
            }
            case 2: {
                cout << "Enter your name: ";
                string name;
                cin >> name;

                qb.resetASkedQuestions();

                int score = 0;
                for (int i = 0; i < 20; i++) {
                    QuestionBank::Question q = qb.getRandomUniqueQuestion();
                    cout << "Question " << (i+1) << ":\n" << q.text << endl;
                    cout << "Pick 'A', 'B', or 'C': ";

                    char answer;
                    cin >> answer;
                    answer = toupper(answer);

                    if (answer == q.correctAnswer) {
                        score++;
                        cout << "Correct!\n\n";
                    } else {
                        cout << "Wrong! Correct answer: " << q.correctAnswer << "\n\n";
                    }
                }

                cout << "Game over! " << name << "'s final score: " << score << " / 20\n";
                updateLeaderboard(leaderboard, name, score);
                break;
            }
            case 3: {
                cout << "Enter new command text: ";
                cin.ignore();
                string text;
                getline(cin, text);

                cout << "Enter correct answer (A/B/C): ";
                char correct;
                cin >> correct;

                qb.addCommand(text, correct);
                cout << "Command added (only saved on exit).\n";
                break;
            }
            case 4: {
                cout << "Enter command text to remove: ";
                cin.ignore();
                string text;
                getline(cin, text);

                if (qb.removeCommand(text)) {
                    cout << "Command removed (only saved on exit).\n";
                } else {
                    cout << "Command not found.\n";
                }
                break;
            }
            case 5: {
                qb.displayAll();
                break;
            }
            case 6: { 
                showLeaderboard(leaderboard);
                break;
            }
            case 7: { 
                saveLeaderboard(leaderboard);
                qb.saveToCSV("commands.csv");
                running = false;
                break;
            }
            default:
                cout << "Invalid choice, try again.\n";
        }
    }

    return 0;
}
