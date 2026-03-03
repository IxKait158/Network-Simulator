#include "Transmission.h"
#include <iomanip>

int Packet::getTotalSize() const {
    return dataSize + headerSize;
}

Transmission::Transmission(Network& net) : network(net), rng(std::random_device{}()), dist(0.0, 1.0) {}

// TCP
// Гарантована доставка з повторними передачами.
TransmissionResult Transmission::simulate_virtual_circuit(int source, int dest, int messageSize, int packetDataSize) {
    TransmissionResult result;
    result.messageSize = messageSize;
    result.packetSize = packetDataSize;
    result.transmissionTime = 0.0;
    result.retransmissions = 0;
    result.packetsLost = 0; // VC не втрачає пакети, він їх повторно надсилає
    result.dataPackets = 0;
    result.controlPackets = 0;
    result.dataTraffic = 0;
    result.controlTraffic = 0;

    auto [dist, prev] = network.dijkstra(source);
    std::vector<int> path = network.reconstruct_path(source, dest, prev);

    if (path.empty() || path.size() < 2)
        return result;

    // Встановлення віртуального каналу (Setup)
    Packet setupPacket;
    setupPacket.headerSize = CONTROL_PACKET_SIZE;
    setupPacket.dataSize = 0;
    setupPacket.isControlPacket = true;

    result.controlPackets++;
    result.controlTraffic += setupPacket.getTotalSize(); // Пакет керування -> Службовий трафік

    for (size_t i = 0; i < path.size() - 1; i++) {
        bool error = false;
        double segmentTime = 0;
        // TCP буде повторювати, поки не встановить з'єднання
        do {
            segmentTime = transmitPacket(setupPacket, path[i], path[i + 1], error);
            result.transmissionTime += segmentTime;
            if (error) result.retransmissions++;
        } while (error);
    }

    // Підтвердження встановлення (Setup ACK)
    Packet setupAckPacket;
    setupAckPacket.headerSize = ACK_SIZE;
    setupAckPacket.dataSize = 0;
    setupAckPacket.isControlPacket = true;

    result.controlPackets++;
    result.controlTraffic += setupAckPacket.getTotalSize(); // Пакет керування -> Службовий трафік

    for (int i = path.size() - 1; i > 0; i--) {
        bool error = false;
        double ackTime = 0;
        do {
            ackTime = transmitPacket(setupAckPacket, path[i], path[i - 1], error);
            result.transmissionTime += ackTime;
            if (error) result.retransmissions++;
        } while (error);
    }

    // Передача даних
    int numPackets = (messageSize + packetDataSize - 1) / packetDataSize;
    result.dataPackets = numPackets;

    for (int pkt = 0; pkt < numPackets; pkt++) {
        int currentDataSize = std::min(packetDataSize, messageSize - pkt * packetDataSize);

        Packet dataPacket;
        dataPacket.dataSize = currentDataSize;
        dataPacket.headerSize = HEADER_SIZE;
        dataPacket.isControlPacket = false;

        // Інформаційний трафік - це корисні дані
        result.dataTraffic += dataPacket.dataSize;
        // Службовий трафік - це заголовок цього пакету даних
        result.controlTraffic += dataPacket.headerSize;

        // Надсилаємо пакет даних (Source -> Dest)
        for (size_t i = 0; i < path.size() - 1; i++) {
            bool error = false;
            double segmentTime = 0;
            // TCP повторює передачу сегменту, доки він не пройде
            do {
                segmentTime = transmitPacket(dataPacket, path[i], path[i + 1], error);
                result.transmissionTime += segmentTime;
                if (error) {
                    result.retransmissions++;
                }
            } while (error);
        }

        // Надсилаємо ACK для цього пакету (Dest -> Source)
        Packet dataAckPacket;
        dataAckPacket.headerSize = ACK_SIZE;
        dataAckPacket.dataSize = 0;
        dataAckPacket.isControlPacket = true;
        result.controlPackets++;
        result.controlTraffic += dataAckPacket.getTotalSize(); // Пакет керування -> Службовий трафік

        for (int i = path.size() - 1; i > 0; i--) {
            bool error = false;
            double ackTime = 0;
            // Надсилаємо ACK
             do {
                ackTime = transmitPacket(dataAckPacket, path[i], path[i - 1], error);
                result.transmissionTime += ackTime;
                if (error) result.retransmissions++;
            } while (error);
        }
    }

    // Розрив з'єднання (Teardown)
    Packet teardownPacket;
    teardownPacket.headerSize = CONTROL_PACKET_SIZE;
    teardownPacket.dataSize = 0;
    teardownPacket.isControlPacket = true;

    result.controlPackets++;
    result.controlTraffic += teardownPacket.getTotalSize(); // Пакет керування -> Службовий трафік

    for (size_t i = 0; i < path.size() - 1; i++) {
        bool error = false;
        double teardownTime = 0;
         do {
            teardownTime = transmitPacket(teardownPacket, path[i], path[i + 1], error);
            result.transmissionTime += teardownTime;
            if (error) result.retransmissions++;
        } while (error);
    }

    result.totalPackets = result.dataPackets + result.controlPackets;

    // Ефективна швидкість = (Доставлені корисні дані) / час
    if (result.transmissionTime > 0)
        result.effectiveRate = result.dataTraffic / result.transmissionTime;
    else
        result.effectiveRate = 0;

    return result;
}

// UDP
// Негарантована доставка.
TransmissionResult Transmission::simulate_datagram(int source, int dest, int messageSize, int packetDataSize) {
    TransmissionResult result;
    result.messageSize = messageSize;
    result.packetSize = packetDataSize;
    result.transmissionTime = 0.0;
    result.retransmissions = 0; // UDP не має повторних передач
    result.packetsLost = 0;
    result.dataPackets = 0;
    result.controlPackets = 0; // UDP не має окремих службових пакетів
    result.dataTraffic = 0;
    result.controlTraffic = 0; // Але має службовий трафік (заголовки)

    auto [dist, prev] = network.dijkstra(source);
    std::vector<int> path = network.reconstruct_path(source, dest, prev);

    if (path.empty() || path.size() < 2)
        return result;

    int numPackets = (messageSize + packetDataSize - 1) / packetDataSize;
    result.dataPackets = numPackets; // Це загальна кількість пакетів, що *намагаємось* відправити

    // Передача даних
    for (int pkt = 0; pkt < numPackets; pkt++) {
        int currentDataSize = std::min(packetDataSize, messageSize - pkt * packetDataSize);

        Packet dataPacket;
        dataPacket.dataSize = currentDataSize;
        // Дейтаграми мають більший заголовок, бо несуть повну адресу
        dataPacket.headerSize = HEADER_SIZE + 20;
        dataPacket.isControlPacket = false;

        bool packetIsLost = false;

        for (size_t i = 0; i < path.size() - 1; i++) {
            bool error = false;
            double segmentTime = transmitPacket(dataPacket, path[i], path[i + 1], error);
            result.transmissionTime += segmentTime;

            if (error) {
                // Пакет ВТРАЧЕНО.
                packetIsLost = true;
                result.packetsLost++;
                // Припиняємо надсилати цей пакет далі по шляху
                break;
            }
        }

        if (!packetIsLost) {
            // Пакет успішно дійшов (до останнього вузла)

            // Інформаційний трафік - це корисні дані
            result.dataTraffic += dataPacket.dataSize;
            // Службовий трафік - це заголовки
            result.controlTraffic += dataPacket.headerSize;
        }
    }

    result.totalPackets = result.dataPackets; // Загальна кількість відправлених пакетів (втрачені + доставлені)

    // Ефективна швидкість рахується тільки для *доставлених* корисних даних
    if (result.transmissionTime > 0)
        result.effectiveRate = result.dataTraffic / result.transmissionTime;
    else
        result.effectiveRate = 0;

    return result;
}

Network& Transmission::get_network() const {
    return network;
}

double Transmission::transmitPacket(const Packet& packet, int fromNode, int toNode, bool& errorOccurred) {
    const Channel* channel = network.get_channel(fromNode, toNode);
    if (!channel) {
        errorOccurred = true;
        return 0.0;
    }

    // Розрахунок часу передачі: розмір_пакету / пропускна_здатність + затримка_каналу + обробка
    double transmissionTime = (packet.getTotalSize() * 8.0) / channel->bandwidth * 1000.0; // в мс
    double propagationDelay = channel->weight;  // затримка поширення (вже в мс)
    double totalTime = transmissionTime + propagationDelay + PROCESSING_DELAY;

    // Для напівдуплексного каналу час передачі подвоюється (треба чекати звільнення каналу)
    if (!channel->isDuplex) {
        totalTime *= 2;  // коефіціент для напівдуплексу
    }

    // Симуляція помилки
    errorOccurred = (dist(rng) < channel->errorProb);

    return totalTime;
}