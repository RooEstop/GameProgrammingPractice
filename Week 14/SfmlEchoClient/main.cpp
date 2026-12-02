#include <SFML/Network.hpp>
#include <iostream>
#include <vector>
#include <string>


struct PlayerInfo
{
    std::string playerName = "";
    std::vector<float> pos = { 0, 0 };
    float healthPoint = 100;
};

sf::Packet& operator<<(sf::Packet& packet, const PlayerInfo& character)
{
    return packet << character.playerName << character.playerName << character.healthPoint;
}

sf::Packet& operator>>(sf::Packet& packet, PlayerInfo& character)
{
    return packet >> character.playerName >> character.playerName >> character.healthPoint;
}

int main() {
    sf::TcpSocket socket;
    if (socket.connect({ 127, 0, 0, 1 }, 53000) != sf::Socket::Status::Done) {
        std::cerr << "Connection failed\n";
        return -1;
    }

    sf::Packet packet;
    PlayerInfo player_1 = { "AAA", {10,10}, 50 };
    packet << player_1;
    if (socket.send(packet) != sf::Socket::Status::Done)
    {
        std::cerr << "Failed to send to client\n";
        return -1;
    }

    sf::Packet response;
    if (socket.receive(response) == sf::Socket::Status::Done) {
        std::string reply;
        response >> reply;
        std::cout << "Server replied: " << reply << "\n";
    }

    return 0;
}
