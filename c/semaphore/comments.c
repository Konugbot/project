#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

// Семафоры для синхронизации потоков
sem_t semaphore;
sem_t semaphore1;
sem_t semaphore2;
sem_t semaphore3;

// Идентификатор последнего потока, захватившего семафор
pthread_t last_thread_with_semaphore;

// Массив для хранения идентификаторов потоков
pthread_t threads[11];

// Прототипы функций потоков
void* thread_A(void* arg);
void* thread_B_C_J(void* arg);
void* thread_D_E_F(void* arg);
void* thread_I_G_H(void* arg);
void* thread_K(void* arg);

// Функция для вывода текущего времени
void look_time() {
    struct timespec current_time;
    clock_gettime(CLOCK_REALTIME, &current_time);

    time_t seconds = current_time.tv_sec;
    struct tm* time_info = localtime(&seconds);

    printf("[%02d:%02d:%02d.%04ld] ", time_info->tm_hour, time_info->tm_min, time_info->tm_sec, current_time.tv_nsec / 1000000);
}

int main() {
    // Инициализация семафоров
    sem_init(&semaphore, 0, 1);
    sem_init(&semaphore1, 0, 1);
    sem_init(&semaphore2, 0, 1);
    sem_init(&semaphore3, 0, 1);

    // Создание начального потока A
    pthread_create(&threads[0], NULL, thread_A, NULL);

    // Уничтожение семафоров
    sem_destroy(&semaphore);
    sem_destroy(&semaphore1);
    sem_destroy(&semaphore2);
    sem_destroy(&semaphore3);

    // Ожидание завершения всех потоков
    pthread_exit(NULL);
}

// Функция для потока A
void* thread_A(void* arg) {
    look_time();
    printf("Поток 'A' начался и ожидает семафор.\n");
    sem_wait(&semaphore); // Ожидание захвата семафора
    look_time();
    printf("Поток 'A' захватывает семафор.\n");
    printf("\n");
    look_time();
    printf("Поток 'A' создал потоки B, C, I, J.\n");

    // Создание потоков B, C, I, J
    pthread_create(&threads[1], NULL, thread_B_C_J, (void*)"B");
    pthread_create(&threads[2], NULL, thread_B_C_J, (void*)"C");
    pthread_create(&threads[3], NULL, thread_I_G_H, (void*)"I");
    pthread_create(&threads[4], NULL, thread_B_C_J, (void*)"J");

    sem_post(&semaphore); // Освобождение семафора
    pthread_exit(NULL);
}

// Функция для потоков B, C и J
void* thread_B_C_J(void* arg) {
    char thread_name = *((char*) arg);
    sleep(1); // Имитирование работы потока
    look_time();
    printf("Поток '%c' начался и ожидает семафор.\n", thread_name);

    // Попытка захватить семафор
    if (sem_trywait(&semaphore1) == 0) {
        printf("\n");
        look_time();
        printf("Поток '%c' захватывает семафор.\n", thread_name);
        
        // Ожидание завершения других потоков
        if(thread_name == 'B'){
            pthread_join(threads[2], NULL);
            pthread_join(threads[4], NULL);
        } else if(thread_name == 'C'){
            pthread_join(threads[1], NULL);
            pthread_join(threads[4], NULL);
        } else if(thread_name == 'J'){
            pthread_join(threads[1], NULL);
            pthread_join(threads[2], NULL);
        }

        last_thread_with_semaphore = thread_name;
        look_time();
        printf("Поток '%c' создал потоки D, E, F и завершается.\n", thread_name);

        // Создание потоков D, E, F
        pthread_create(&threads[5], NULL, thread_D_E_F, (void*)"D");
        pthread_create(&threads[6], NULL, thread_D_E_F, (void*)"E");
        pthread_create(&threads[7], NULL, thread_D_E_F, (void*)"F");
		
        sem_post(&semaphore1); // Освобождение семафора
    } else {
        look_time();
        printf("Поток '%c' завершается.\n", thread_name);
    }

    pthread_exit(NULL);
}

// Функция для потоков D, E и F
void* thread_D_E_F(void* arg) {
    char thread_name = *((char*) arg);
    look_time();
    printf("Поток '%c' начался и ожидает семафор.\n", thread_name);

    // Попытка захватить семафор
    if (sem_trywait(&semaphore2) == 0) {
        printf("\n");
        look_time();
        printf("Поток '%c' захватывает семафор.\n", thread_name);

        // Ожидание завершения других потоков
        if(thread_name == 'D'){
            pthread_join(threads[6], NULL);
            pthread_join(threads[7], NULL);
        } else if(thread_name == 'E'){
            pthread_join(threads[5], NULL);
            pthread_join(threads[7], NULL);
        } else {
            pthread_join(threads[5], NULL);
            pthread_join(threads[6], NULL);
        }

        last_thread_with_semaphore = thread_name;

        // Создание потоков G, H
        pthread_create(&threads[8], NULL, thread_I_G_H, (void*)"G");
        pthread_create(&threads[9], NULL, thread_I_G_H, (void*)"H");

        look_time();
        printf("Поток '%c' создал потоки G, H и завершается.\n", thread_name);

        sem_post(&semaphore2); // Освобождение семафора
    } else {
        look_time();
        printf("Поток '%c' завершается.\n", thread_name);
    }

    pthread_exit(NULL);
}

// Функция для потоков I, G и H
void* thread_I_G_H(void* arg) {
    char thread_name = *((char*) arg);
    sleep(2); // Имитирование работы потока
    look_time();
    printf("Поток '%c' начался и ожидает семафор.\n", thread_name);

    // Попытка захватить семафор
    if (sem_trywait(&semaphore3) == 0) {
        printf("\n");
        look_time();
        printf("Поток '%c' захватывает семафор.\n", thread_name);

        // Ожидание завершения других потоков
        if(thread_name == 'I'){
            pthread_join(threads[8], NULL);
            pthread_join(threads[9], NULL);
        } else if(thread_name == 'G'){
            pthread_join(threads[3], NULL);
            pthread_join(threads[9], NULL);
        } else {
            pthread_join(threads[3], NULL);
            pthread_join(threads[8], NULL);
        }

        last_thread_with_semaphore = thread_name;

        // Создание финального потока K
        pthread_create(&threads[10], NULL, thread_K, NULL);

        look_time();
        printf("Поток '%c' создал поток K и завершается.\n", thread_name);

        sem_post(&semaphore3); // Освобождение семафора
    } else {
        look_time();
        printf("Поток '%c' завершается.\n", thread_name);
    }

    pthread_exit(NULL);
}

// Функция для потока K
void* thread_K(void* arg) {
    look_time();
    printf("Поток 'K' начался.\n");
    printf("The end\n");

    // Ожидание завершения всех потоков
    pthread_join(threads[10], NULL);
    pthread_exit(NULL);
}

