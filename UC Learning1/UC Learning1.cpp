#include <iostream>
#include <string>
#include <Windows.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>

struct Player {
    float x, y, z;
    std::string name;
};

std::string getRandomName() {
    const std::vector<std::string> names = {
        "Alpha", "Bravo", "Charlie", "Delta", "Echo", "Foxtrot", "Ghost", "Hunter", "Inferno", "Joker", "Very long name here", "123456789123456789123456789"
    };
    return names[rand() % names.size()];
}

void toLower(std::string& s) {
    std::transform(s.begin(), s.end(), s.begin(), ::tolower);
}

void move(Player &player, float x = 0.0f, float y = 0.0f, float z = 0.0f) {
    player.y += y;
    player.x += x;
    player.z += z;
}

std::vector<Player> players;

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    std::string input;

    int totalPlayers = 50;
    for (int i = 0; i < totalPlayers; ++i) {
        Player p;
        p.x = static_cast<float>(rand() % 100);
        p.y = static_cast<float>(rand() % 100);
        p.z = static_cast<float>(rand() % 100);
        p.name = getRandomName();

        std::cout << "Created: " << p.name << std::endl;
        players.push_back(p);
    }

    int playerIndex = -1;
    std::cout << "Total players: " << totalPlayers << std::endl;
    std::cout << "Move player " << playerIndex << " (up / down / left / right) or 'exit': " << std::endl;

    while (true) {     
        if (playerIndex == -1) {
            std::cout << "Enter a player index" << std::endl;
            std::getline(std::cin, input);
            toLower(input);
            int index = std::stoi(input);
            if(index < 0 || index >= totalPlayers){
                std::cout << "Invalid input!" << std::endl;
                continue;
            }
            playerIndex = index;
            std::cout << "Player selected: " << players[playerIndex].name << std::endl;
        }

        std::getline(std::cin, input);
        toLower(input);

        if (input == "exit") break;

        // Move player[0]
        Player& player = players[playerIndex];
        float movementAmount = static_cast<float>(rand() % 100);
        if (input == "up") {
            move(player, 0.0f, movementAmount);
            //player.y += movementAmount;
            std::cout << "Increased value " << player.y << std::endl;
        }
        else if (input == "down") {
            move(player, 0.0f, -movementAmount);
            //player.y -= movementAmount;
            std::cout << "Decreased value " << player.y << std::endl;
        }
        else if (input == "left") {           
            move(player, -movementAmount);
            //player.x -= movementAmount;
            std::cout << "Decreased value " << player.x << std::endl;
        }
        else if (input == "right") {
            move(player, movementAmount);
            //player.x += movementAmount;
            std::cout << "Increased value " << player.x << std::endl;
        }
        else std::cout << "Invalid input!\n";
    }

    return 0;
}