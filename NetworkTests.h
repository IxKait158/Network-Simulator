#ifndef NETWORKTESTS_H
#define NETWORKTESTS_H

#include <vector>

#include "Transmission.h"

class NetworkTests {
public:
    NetworkTests(Network& net);
    ~NetworkTests();

    // Головна функція конфігурації
    void configurate_test_network();
    // Конфігурація параметрів тестування
    void configure_test_parameters();

    // Запуск тесту сталий розмір повідомлення/пакету
    void run_test1(int source = 0, int dest = 23);
    // Запуск тесту сталий розмір пакету
    void run_test2(int source = 0, int dest = 23);
    // Запуск тесту вплив помилок передачі
    void run_test3(int source = 0, int dest = 23);

    // Запуск усіх тестів одночасно
    void run_all_tests(int source = 0, int dest = 23);

    // Гетери
    const Network& get_network() const;
    Transmission& get_transmission();

private:
    Transmission* defaultTransmission;
    Transmission* customTransmission;
    Network* customNetwork;
    bool useCustomNetwork;
    std::vector<int> messageSizes = {1024, 2048, 3072, 4092, 5116, 6140};  // Розмір повідомлень
    std::vector<int> packetSizes = {256, 384, 512, 768, 1024, 1536};       // Розмір пакетів
};

#endif //NETWORKTESTS_H
