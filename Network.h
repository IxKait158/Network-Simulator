#ifndef NETWORK_H
#define NETWORK_H

#include <iostream>
#include <vector>
#include <queue>
#include <limits>

const int INF = std::numeric_limits<int>::max();

// Структура для представлення каналу зв'язку
struct Channel {
    int destination;        // Вузол призначення
    int weight;            // Вага лінії (час передачі в мс)
    bool isDuplex;         // Тип каналу: true - дуплексний, false - напівдуплексний
    double errorProb;      // Ймовірність виникнення помилок
    int bandwidth;         // Пропускна здатність (біт/с)

    Channel(int dest, int w, bool duplex, double err, int bw = 1000000);
};

class Network {
public:
    Network(int n = 0);
    virtual ~Network() = default;

    // Додати канал між вузлами
    void add_channel(int from, int to, int w, bool duplex, double err, int bw = 1000000);
    // Додати робочу станцію до вузла
    void add_workstation(int nodeId);

    // Алгоритм Дейкстри для пошуку найкоротших шляхів
    std::pair<std::vector<int>, std::vector<int>> dijkstra(int source) const;
    // Пошук маршруту з мінімальною кількістю транзитних ділянок
    std::pair<std::vector<int>, std::vector<int>> dijkstra_for_hops(int source) const;
    // Відновлення шляху з масиву попередніх вузлів
    std::vector<int> reconstruct_path(int source, int destination, const std::vector<int>& prev) const;

    // Конфігурація топології мережі
    void configure_network_topology();
    // Генерація рандомної мережі
    void generate_random_network();
    // Ручна конфігурація мережі
    void configure_manual_network();

    // Гетери
    int get_num_nodes() const;
    const std::vector<int>& get_workstations() const; // Тепер повертає вузли, до яких підключені РС
    const std::vector<std::vector<Channel>>& get_adjacency_list() const;
    const Channel* get_channel(int from, int to) const;

private:
    const std::vector<int> weights = {3, 5, 6, 8, 10, 12, 17, 20, 25, 27};  // Можливі ваги каналів

    int numNodes;                                                           // кількість комунікаційних вузлів
    std::vector<std::vector<Channel>> adjacencyList;                        // список суміжності
    std::vector<int> workstations;                                          // Вузли, що мають підключені РС
    std::vector<int> workstationNodes;                                      // ID вузлів, які є РС
};

// Функція для створення мережі
Network createNetwork();

#endif //NETWORK_H