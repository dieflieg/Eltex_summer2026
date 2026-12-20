#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tests.h"
#define MAX_PRIORITY 256 // Максимальное число уровней приоритета (0..255)


// Узел односвязного списка: хранит строку и указатель на следующий узел
typedef struct Node {
    char data[256];
    struct Node* next;
} Node;

// Очередь с приоритетами (для каждого приоритета своя голова списка)
typedef struct {
    Node* heads[MAX_PRIORITY];
} PriorityQueue;  

// Инициализация голов списков (0)
void init_queue(PriorityQueue* queue) {
    for (int i = 0; i < MAX_PRIORITY; ++i) {
        queue->heads[i] = NULL;
    }
}

// Добавляет элемент в конец списка нужного приоритета (FIFO внутри уровня)
void enqueue(PriorityQueue* queue, const char* data, unsigned char priority) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    // выделение памяти под новый узел
    if (!new_node) {
        perror("Ошибка выделения памяти");
        exit(EXIT_FAILURE);
    }
    // копируем строку
    strncpy(new_node->data, data, 255);
    new_node->data[255] = '\0';
    new_node->next = NULL;
    // Указатель на голову нужного списка
    Node** head = &queue->heads[priority];
    if (*head == NULL) { // если список пуст - новый узел первый 
        *head = new_node;
    } else { // список не пуст - нужно добавить в
        Node* current = *head;
        // идём по списку, пока у текущего узла есть следующий
        // когда current->next == NULL, значит current - последний узел (хвост)
        while (current->next) current = current->next;
        current->next = new_node;
    }
}

// Извлечение элемента с указанным приоритетом
char* dequeue_exact(PriorityQueue* queue, unsigned char priority) {
    Node** head = &queue->heads[priority];
    if (*head == NULL) return NULL; // список этого приоритета пуст

    Node* temp = *head;  // запоминаем извлекаемый узел
    char* result = strdup(temp->data); // копия для возврата
    *head = temp->next;                // сдвигаем голову
    free(temp);                        // освобождаем узел
    return result;
}

// Извлечение элемента с приоритетом не ниже заданного (важнее или равно)
// меньше число = важнее
char* dequeue_min_priority(PriorityQueue* queue, unsigned char min_priority) {
    for (int i = 0; i <= (int)min_priority; ++i) {
        char* result = dequeue_exact(queue, i);
        if (result) return result;
    }
    return NULL;  // подходящих элементов нет
}

// Извлечение первого в очереди (элеменнта с наибольшим приоритетом)
char* dequeue_any(PriorityQueue* queue) {
    for (int i = 0; i < MAX_PRIORITY; ++i) {
        char* result = dequeue_exact(queue, i);
        if (result) return result;
    }
    return NULL;
}

// Освобождение всех узлов очереди
void free_queue(PriorityQueue* queue) {
    for (int i = 0; i < MAX_PRIORITY; ++i) {
        Node* current = queue->heads[i];
        while (current) {
            Node* next = current->next;
            free(current);
            current = next;
        }
        queue->heads[i] = NULL;
    }
}

// Печатает содержимое очереди, не извлекая элементы
void print_queue(const PriorityQueue* queue) {
    int total = 0;
    for (int i = 0; i < MAX_PRIORITY; ++i) {
        const Node* current = queue->heads[i];
        while (current) {
            printf("  + %s\n", current->data);
            current = current->next;
            ++total;
        }
    }
    if (total == 0) {
        printf("  (пусто)\n");
    }
}

// Демонстрация работы очереди
void run_demo() {
    PriorityQueue queue;
    init_queue(&queue);

    // Кладём 5 сообщений с разными приоритетами
    printf("=== Добавляем сообщения A, B, C, D, E (меньше число = важнее) ===\n");
    enqueue(&queue, "Сообщение A (prio 10)",  10);  
    enqueue(&queue, "Сообщение B (prio 5)",   5);   
    enqueue(&queue, "Сообщение C (prio 250)", 250); 
    enqueue(&queue, "Сообщение D (prio 5)",   5);   
    enqueue(&queue, "Сообщение E (prio 200)", 200); 
    print_queue(&queue);         // покажем исходный набор

    // извлекаем первый в очереди = самый важный (5 -> B)
    printf("dequeue_any: первый в очереди\n");
    char* msg = dequeue_any(&queue);
    if (msg) { printf("-> %s\n", msg); free(msg); }
    printf("Осталось в очереди:\n");
    print_queue(&queue);  // видно A, C, D, E без извлечения

    // извлекаем приоритет не ниже заданного (D(5) и A(10))
    printf("dequeue_min_priority(10): приоритет не ниже 10\n");
    while ((msg = dequeue_min_priority(&queue, 5)) != NULL) {
        printf("-> %s\n", msg);
        free(msg);
    }
    printf("Осталось в очереди:\n");
    print_queue(&queue);   // видно C, E

    // извлекаем строго приоритет 200
    printf("dequeue_exact(200): приоритет строго 200\n");
    while ((msg = dequeue_exact(&queue, 200)) != NULL) {
        printf("-> %s\n", msg);
        free(msg);
    }
    printf("Осталось в очереди:\n");
    print_queue(&queue);              // видно C

    // освобождаем то, что осталось
    printf("\n=== Очистка очереди ===\n");
    free_queue(&queue);               // здесь освобождает C
    printf("Очередь пуста:\n");
    print_queue(&queue);              // (пусто)
}

int main() {
    int choice;
    
    do {
        printf("\n1. Демонстрация работы очереди\n");
        printf("2. Запустить юнит-тесты\n");
        printf("0. Выход\n");
        printf("Выберите действие: ");
        
        if (scanf("%d", &choice) != 1) {
            char temp[100];
            fgets(temp, sizeof(temp), stdin);
            printf("Ошибка: введите число!\n");
            continue;
        }
        
        char temp[100];
        fgets(temp, sizeof(temp), stdin);

        switch(choice) {
            case 1:
                run_demo();
                break;
            case 2:
                run_all_tests();
                break;
            case 0:
                printf("Выход из программы...\n");
                break;
            default:
                printf("Неверный выбор!\n");
        }
    } while (choice != 0);
    
    return 0;
}