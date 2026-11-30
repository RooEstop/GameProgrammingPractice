#include <SFML/Network.hpp>
#include <iostream>

int main() {
    sf::TcpSocket socket;
    if (socket.connect({ 127, 0, 0, 1 }, 53000) != sf::Socket::Status::Done) {
        std::cerr << "Connection failed\n";
        return -1;
    }

    sf::Packet packet;
    packet << "Hello from client!";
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
