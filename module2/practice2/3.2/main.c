#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include "network.h"

int main(int argc, char *argv[]) {
    // Если передан аргумент --test или -t, запускаем тесты
    if (argc == 2 && (strcmp(argv[1], "--test") == 0 || strcmp(argv[1], "-t") == 0)) {
        run_all_tests();
        return 0;
    }
    
    // Проверяем количество аргументов командной строки
    // Ожидается: ./program <gateway> <mask> <N>
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <gateway> <mask> <N>\n", argv[0]);
        fprintf(stderr, "Example: %s 192.168.1.1 255.255.255.0 1000\n", argv[0]);
        fprintf(stderr, "Tests:   %s --test\n", argv[0]);
        return 1;
    }

    // Инициализация генератора случайных чисел текущим временем
    // Это гарантирует, что при каждом запуске будут разные последовательности
    srand(time(NULL));

    // Парсинг параметров из аргументов командной строки
    uint32_t gateway = ip_to_int(argv[1]); // IP-адрес шлюза
    uint32_t mask = ip_to_int(argv[2]);    // Маска подсети
    int N = atoi(argv[3]);                 // Количество пакетов для обработки
    
    // Проверяем корректность маски подсети
    if (!is_valid_mask(mask)) {
        fprintf(stderr, "Invalid subnet mask: %s\n", argv[2]);
        return 1;
    }

    // Вычисляем адрес подсети шлюза (базовый адрес сети)
    uint32_t subnet = gateway & mask;

    // Отладочный вывод параметров
    printf("Gateway: 0x%08X (%s)\n", gateway, argv[1]);
    printf("Mask:    0x%08X (%s)\n", mask, argv[2]);
    printf("Subnet:  0x%08X\n", subnet);
    printf("Packets: %d\n\n", N);

    // Счётчики для статистики
    int same_subnet = 0; // Количество пакетов для своей подсети

    // Обработка N пакетов
    for (int i = 0; i < N; i++) {
        // Генерируем случайный IP-адрес назначения
        uint32_t ip = generate_random_ip();
        
        // Проверяем, принадлежит ли сгенерированный IP к нашей подсети
        if (is_in_subnet(ip, gateway, mask)) {
            same_subnet++;
        }
    }

    // Вывод итоговой статистики
    int other_networks = N - same_subnet;
    printf("Results:\n");
    printf("Same subnet: %d (%.2f%%)\n", 
           same_subnet, (double)same_subnet / N * 100);
    printf("Other networks: %d (%.2f%%)\n", 
           other_networks, (double)other_networks / N * 100);

    return 0;
}