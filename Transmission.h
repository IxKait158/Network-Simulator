#ifndef TRANSMISSION_H
#define TRANSMISSION_H

#include <random>

#include "Network.h"

// Структура для представлення пакету
struct Packet {
    int source;           // Джерело
    int destination;      // Призначення
    int sequenceNum;      // Порядковий номер пакету
    int dataSize;         // Розмір даних (байти)
    int headerSize;       // Розмір заголовка (байти)
    bool isControlPacket; // Чи є це службовий пакет

    int getTotalSize() const;
};

// Результати тесту передачі
struct TransmissionResult {
    int messageSize;           // Розмір повідомлення (байти)
    int packetSize;            // Розмір пакету даних (байти)
    int totalPackets;          // Загальна кількість пакетів
    int dataPackets;           // Кількість інформаційних пакетів
    int controlPackets;        // Кількість службових пакетів
    int dataTraffic;           // Інформаційний трафік (байти)
    int controlTraffic;        // Службовий трафік (байти)
    double transmissionTime;   // Час передачі (мс)
    double effectiveRate;      // Ефективна швидкість (байт/мс)
    int retransmissions;       // Кількість повторних передач (для VC)
    int packetsLost;           // Кількість втрачених пакетів (для DG)
};

class Transmission {
public:
    Transmission(Network& net);
    ~Transmission() = default;

    // Симуляція передачі
    TransmissionResult simulate_virtual_circuit(int source, int dest, int messageSize, int packetDataSize);
    TransmissionResult simulate_datagram(int source, int dest, int messageSize, int packetDataSize);

    // Отримання мережі
    Network& get_network() const;

private:
    Network& network;

    // Генератор випадкових чисел для симуляції помилок
    std::mt19937 rng;
    std::uniform_real_distribution<double> dist;

    const int HEADER_SIZE = 40;              // Розмір заголовка пакету (байти)
    const int CONTROL_PACKET_SIZE = 64;      // Розмір службового пакету (байти)
    const int ACK_SIZE = 20;                 // Розмір підтвердження (байти)
    const double PROCESSING_DELAY = 0.5;     // Затримка обробки на вузлі (мс)

    // Симуляція передачі пакету через канал
    double transmitPacket(const Packet& packet, int fromNode, int toNode, bool& errorOccurred);
};

#endif //TRANSMISSION_H