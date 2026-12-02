#include <SFML/Network.hpp>
#include <iostream>
#include <string>
#include <vector>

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
    sf::TcpListener listener;
    if (listener.listen(53000) != sf::Socket::Status::Done) {
        std::cerr << "Failed to bind listener\n";
        return -1;
    }

    sf::TcpSocket client;
    if (listener.accept(client) != sf::Socket::Status::Done) {
        std::cerr << "Failed to accept client\n";
        return -1;
    }

    sf::Packet packet;
    if (client.receive(packet) == sf::Socket::Status::Done) {
        PlayerInfo clientData;
        packet >> clientData;

        std::string message = clientData.playerName;
        
        std::cout << "Received Player Name: " << message << "\n";

        // Echo back
        sf::Packet response;
        response << "Echo: Player Name is" + message;
        if (client.send(response) != sf::Socket::Status::Done)
        {
            std::cerr << "Failed to send to client\n";
            return -1;
        }

    }

    return 0;
}
