#include "NetworkTests.h"
#include <iostream>
#include <iomanip>
#include <random>
#include <algorithm>

NetworkTests::NetworkTests(Network& net)
    : defaultTransmission(new Transmission(net)), customTransmission(nullptr), customNetwork(nullptr),
    useCustomNetwork(false) {}

NetworkTests::~NetworkTests() {
    delete defaultTransmission;
    if (useCustomNetwork) {
        delete customTransmission;
        delete customNetwork;
    }
}

void NetworkTests::configurate_test_network() {
    std::cout << "\n╔═══════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║              КОНФІГУРАЦІЯ ТЕСТОВОЇ МЕРЕЖІ                         ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════════════╝\n\n";

    std::cout << "Що ви хочете налаштувати?\n";
    std::cout << "  1 - Тільки параметри тестування (розміри повідомлень/пакетів)\n";
    std::cout << "  2 - Тільки топологію мережі (вузли, канали)\n";
    std::cout << "  3 - Все разом (мережа + параметри тестування)\n";
    std::cout << "  4 - Залишити стандартну конфігурацію\n";
    std::cout << "\nВаш вибір (1-4): ";

    int mainChoice;
    std::cin >> mainChoice;

    if (mainChoice == 2 || mainChoice == 3) {
        if (customNetwork)
            delete customNetwork;
        customNetwork = new Network();
        customNetwork->configure_network_topology();

        if (customTransmission)
            delete customTransmission;
        customTransmission = new Transmission(*customNetwork);

        useCustomNetwork = true;
    }

    if (mainChoice == 1 || mainChoice == 3) {
        configure_test_parameters();
    }

    if (mainChoice == 4) {
        std::cout << "\nВикористовується стандартна конфігурація.\n";
    }

    std::cout << "\n╔═══════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║              КОНФІГУРАЦІЮ ЗАВЕРШЕНО                               ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════════════╝\n\n";
}

void NetworkTests::configure_test_parameters() {
    std::cout << "\n╔═══════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║           КОНФІГУРАЦІЯ ПАРАМЕТРІВ ТЕСТУВАННЯ                      ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════════════╝\n\n";

    std::cout << "Оберіть режим конфігурації:\n";
    std::cout << "  1 - Рандомні значення розмірів повідомлень та пакетів\n";
    std::cout << "  2 - Встановити значення вручну\n";
    std::cout << "  3 - Залишити стандартні значення\n";
    std::cout << "\nВаш вибір (1-3): ";

    int choice;
    std::cin >> choice;

    if (choice == 1) {
        // Рандомна конфігурація
        std::random_device rd;
        std::mt19937 gen(rd());

        // Генеруємо випадкові розміри повідомлень (від 1KB до 1MB)
        std::uniform_int_distribution<> msgDist(1024, 1048576);
        messageSizes.clear();
        std::cout << "\nГенеруємо 10 випадкових розмірів повідомлень...\n";
        for (int i = 0; i < 10; i++) {
            messageSizes.push_back(msgDist(gen));
        }
        std::sort(messageSizes.begin(), messageSizes.end());

        std::cout << "Згенеровані розміри повідомлень (байт): ";
        for (size_t i = 0; i < messageSizes.size(); i++) {
            std::cout << messageSizes[i];
            if (i < messageSizes.size() - 1) std::cout << ", ";
        }
        std::cout << "\n";

        // Генеруємо випадкові розміри пакетів (від 64 до 4096 байт)
        std::uniform_int_distribution<> pktDist(64, 4096);
        packetSizes.clear();
        std::cout << "\nГенеруємо 5 випадкових розмірів пакетів...\n";
        for (int i = 0; i < 5; i++) {
            packetSizes.push_back(pktDist(gen));
        }
        std::sort(packetSizes.begin(), packetSizes.end());

        std::cout << "Згенеровані розміри пакетів (байт): ";
        for (size_t i = 0; i < packetSizes.size(); i++) {
            std::cout << packetSizes[i];
            if (i < packetSizes.size() - 1) std::cout << ", ";
        }
        std::cout << "\n";

    } else if (choice == 2) {
        // Ручна конфігурація
        messageSizes.clear();
        packetSizes.clear();

        std::cout << "\n=== КОНФІГУРАЦІЯ РОЗМІРІВ ПОВІДОМЛЕНЬ ===\n";
        std::cout << "Скільки різних розмірів повідомлень ви хочете тестувати? (1-20): ";
        int numMessages;
        std::cin >> numMessages;
        numMessages = std::max(1, std::min(20, numMessages));

        std::cout << "Введіть розміри повідомлень (у байтах):\n";
        for (int i = 0; i < numMessages; i++) {
            int size;
            std::cout << "  Розмір " << (i + 1) << ": ";
            std::cin >> size;
            if (size > 0) {
                messageSizes.push_back(size);
            } else {
                std::cout << "    Невірне значення, пропускаємо...\n";
                i--;
            }
        }
        std::sort(messageSizes.begin(), messageSizes.end());

        std::cout << "\n=== КОНФІГУРАЦІЯ РОЗМІРІВ ПАКЕТІВ ===\n";
        std::cout << "Скільки різних розмірів пакетів ви хочете тестувати? (1-10): ";
        int numPackets;
        std::cin >> numPackets;
        numPackets = std::max(1, std::min(10, numPackets));

        std::cout << "Введіть розміри пакетів (у байтах):\n";
        for (int i = 0; i < numPackets; i++) {
            int size;
            std::cout << "  Розмір " << (i + 1) << ": ";
            std::cin >> size;
            if (size > 0) {
                packetSizes.push_back(size);
            } else {
                std::cout << "    Невірне значення, пропускаємо...\n";
                i--;
            }
        }
        std::sort(packetSizes.begin(), packetSizes.end());

        std::cout << "\nКонфігурація завершена!\n";

    } else {
        // Стандартні значення (вже встановлені в NetworkTests.h)
        std::cout << "\nВикористовуються стандартні значення:\n";
        std::cout << "Розміри повідомлень: ";
        for (size_t i = 0; i < messageSizes.size(); i++) {
            std::cout << messageSizes[i];
            if (i < messageSizes.size() - 1) std::cout << ", ";
        }
        std::cout << "\nРозміри пакетів: ";
        for (size_t i = 0; i < packetSizes.size(); i++) {
            std::cout << packetSizes[i];
            if (i < packetSizes.size() - 1) std::cout << ", ";
        }
        std::cout << "\n";
    }
}

void NetworkTests::run_test1(int source, int dest) {
    std::cout << "Маршрут: від робочої станції " << source << " до робочої станції " << dest << "\n\n";

    std::cout << "═══ ТЕСТ 1: Розмір пакету = 512 байт ═══\n\n";
    std::cout << "┌────────────┬────────────────────────────────────────────────────────┬────────────────────────────────────────────────────────┐\n";
    std::cout << "│  Розмір    │                     Віртуальний канал                  │                     Дейтаграмний режим                 │\n";
    std::cout << "│  повідом.  ├──────────┬───────┬────────┬────────┬────────┬──────────┼──────────┬───────┬────────┬────────┬────────┬──────────┤\n";
    std::cout << "│  (байт)    │ Час(мс)  │Служб. │Інформ. │Служб.  │Інформ. │Швидкість │ Час(мс)  │Служб. │Інформ. │Служб.  │Інформ. │Швидкість │\n";
    std::cout << "│            │          │трафік │трафік  │пакетів │пакетів │          │          │трафік │трафік  │пакетів │пакетів │          │\n";
    std::cout << "├────────────┼──────────┼───────┼────────┼────────┼────────┼──────────┼──────────┼───────┼────────┼────────┼────────┼──────────┤\n";

    Transmission& trans = get_transmission();

    for (int msgSize : messageSizes) {

        TransmissionResult vcResult = trans.simulate_virtual_circuit(source, dest, msgSize, 512);
        TransmissionResult dgResult = trans.simulate_datagram(source, dest, msgSize, 512);

        std::cout << "│" << std::setw(11) << msgSize << " │";
        std::cout << std::setw(9) << std::fixed << std::setprecision(2) << vcResult.transmissionTime << " │";
        std::cout << std::setw(6) << vcResult.controlTraffic << " │";
        std::cout << std::setw(7) << vcResult.dataTraffic << " │";
        std::cout << std::setw(7) << vcResult.controlPackets << " │";
        std::cout << std::setw(7) << vcResult.dataPackets << " │";
        std::cout << std::setw(9) << std::setprecision(3) << vcResult.effectiveRate << " │";

        std::cout << std::setw(9) << std::fixed << std::setprecision(2) << dgResult.transmissionTime << " │";
        std::cout << std::setw(6) << dgResult.controlTraffic << " │";
        std::cout << std::setw(7) << dgResult.dataTraffic << " │";
        std::cout << std::setw(7) << dgResult.controlPackets << " │";
        std::cout << std::setw(7) << dgResult.dataPackets << " │";
        std::cout << std::setw(9) << std::setprecision(3) << dgResult.effectiveRate << " │\n";
    }
    std::cout << "└────────────┴──────────┴───────┴────────┴────────┴────────┴──────────┴──────────┴───────┴────────┴────────┴────────┴──────────┘\n\n";
}

void NetworkTests::run_test2(int source, int dest) {
    std::cout << "Маршрут: від робочої станції " << source << " до робочої станції " << dest << "\n\n";

    std::cout << "═══ ТЕСТ 2: Розмір повідомлення = 32768 байт ═══\n\n";
    std::cout << "┌────────────┬────────────────────────────────────────────────────────┬────────────────────────────────────────────────────────┐\n";
    std::cout << "│   Розмір   │                     Віртуальний канал                  │                     Дейтаграмний режим                 │\n";
    std::cout << "│   пакету   ├──────────┬───────┬────────┬────────┬────────┬──────────┼──────────┬───────┬────────┬────────┬────────┬──────────┤\n";
    std::cout << "│   (байт)   │ Час(мс)  │Служб. │Інформ. │Служб.  │Інформ. │Швидкість │ Час(мс)  │Служб. │Інформ. │Служб.  │Інформ. │Швидкість │\n";
    std::cout << "│            │          │трафік │трафік  │пакетів │пакетів │          │          │трафік │трафік  │пакетів │пакетів │          │\n";
    std::cout << "├────────────┼──────────┼───────┼────────┼────────┼────────┼──────────┼──────────┼───────┼────────┼────────┼────────┼──────────┤\n";

    Transmission& trans = get_transmission();

    for (int pktSize : packetSizes) {

        TransmissionResult vcResult = trans.simulate_virtual_circuit(source, dest, 32768, pktSize);
        TransmissionResult dgResult = trans.simulate_datagram(source, dest, 32768, pktSize);

        std::cout << "│" << std::setw(11) << pktSize << " │";
        std::cout << std::setw(9) << std::fixed << std::setprecision(2) << vcResult.transmissionTime << " │";
        std::cout << std::setw(6) << vcResult.controlTraffic << " │";
        std::cout << std::setw(7) << vcResult.dataTraffic << " │";
        std::cout << std::setw(7) << vcResult.controlPackets << " │";
        std::cout << std::setw(7) << vcResult.dataPackets << " │";
        std::cout << std::setw(9) << std::setprecision(3) << vcResult.effectiveRate << " │";

        std::cout << std::setw(9) << std::fixed << std::setprecision(2) << dgResult.transmissionTime << " │";
        std::cout << std::setw(6) << dgResult.controlTraffic << " │";
        std::cout << std::setw(7) << dgResult.dataTraffic << " │";
        std::cout << std::setw(7) << dgResult.controlPackets << " │";
        std::cout << std::setw(7) << dgResult.dataPackets << " │";
        std::cout << std::setw(9) << std::setprecision(3) << dgResult.effectiveRate << " │\n";
    }
    std::cout << "└────────────┴──────────┴───────┴────────┴────────┴────────┴──────────┴──────────┴───────┴────────┴────────┴────────┴──────────┘\n\n";
}


void NetworkTests::run_test3(int source, int dest) {
    std::cout << "═══ ТЕСТ 3: Вплив помилок передачі (повідомлення = 32768 байт) ═══\n\n";
    std::cout << "┌────────────┬────────────────────────────────────────────────────────┬────────────────────────────────────────────────────────┐\n";
    std::cout << "│   Розмір   │                     Віртуальний канал                  │                     Дейтаграмний режим                 │\n";
    std::cout << "│   пакету   ├──────────┬───────┬────────┬────────┬────────┬──────────┼──────────┬───────┬────────┬────────┬────────┬──────────┤\n";
    std::cout << "│   (байт)   │ Час(мс)  │Служб. │Інформ. │Служб.  │Інформ. │Повторних │ Час(мс)  │Служб. │Інформ. │Служб.  │Інформ. │Втрачених │\n";
    std::cout << "│            │          │трафік │трафік  │пакетів │пакетів │передач   │          │трафік │трафік  │пакетів │пакетів │пакетів   │\n";
    std::cout << "├────────────┼──────────┼───────┼────────┼────────┼────────┼──────────┼──────────┼───────┼────────┼────────┼────────┼──────────┤\n";

    Transmission& trans = get_transmission();

    for (int pktSize : packetSizes) {

        TransmissionResult vcResult = trans.simulate_virtual_circuit(source, dest, 32768, pktSize);
        TransmissionResult dgResult = trans.simulate_datagram(source, dest, 32768, pktSize);

        std::cout << "│" << std::setw(11) << pktSize << " │";
        std::cout << std::setw(9) << std::fixed << std::setprecision(2) << vcResult.transmissionTime << " │";
        std::cout << std::setw(6) << vcResult.controlTraffic << " │";
        std::cout << std::setw(7) << vcResult.dataTraffic << " │";
        std::cout << std::setw(7) << vcResult.controlPackets << " │";
        std::cout << std::setw(7) << vcResult.dataPackets << " │";
        std::cout << std::setw(9) << std::setprecision(3) << vcResult.retransmissions << " │";

        std::cout << std::setw(9) << std::fixed << std::setprecision(2) << dgResult.transmissionTime << " │";
        std::cout << std::setw(6) << dgResult.controlTraffic << " │";
        std::cout << std::setw(7) << dgResult.dataTraffic << " │";
        std::cout << std::setw(7) << dgResult.controlPackets << " │";
        std::cout << std::setw(7) << dgResult.dataPackets << " │";
        std::cout << std::setw(9) << std::setprecision(3) << dgResult.packetsLost << " │\n";
    }
    std::cout << "└────────────┴──────────┴───────┴────────┴────────┴────────┴──────────┴──────────┴───────┴────────┴────────┴────────┴──────────┘\n\n";
}

void NetworkTests::run_all_tests(int source, int dest) {
    std::cout << "\n╔═══════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║                           СЕРІЯ ТЕСТІВ                            ║\n";
    std::cout << "║                 Передача повідомлень різного розміру              ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════════════════╝\n\n";

    run_test1(source, dest);
    run_test2(source, dest);
    run_test3(source, dest);
}

const Network& NetworkTests::get_network() const {
    return useCustomNetwork && customTransmission
        ? customTransmission->get_network()
        : defaultTransmission->get_network();
}

Transmission& NetworkTests::get_transmission() {
    return useCustomNetwork && customTransmission
        ? *customTransmission
        : *defaultTransmission;
}