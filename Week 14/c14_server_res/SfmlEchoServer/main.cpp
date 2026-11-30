#include <SFML/Network.hpp>
#include <iostream>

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
        std::string message;
        packet >> message;
        std::cout << "Received: " << message << "\n";

        // Echo back
        sf::Packet response;
        response << "Echo: " + message;
        if (client.send(response) != sf::Socket::Status::Done)
        {
            std::cerr << "Failed to send to client\n";
            return -1;
        }

    }

    return 0;
}
