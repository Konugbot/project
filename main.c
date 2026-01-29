#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Структура для передачи аргументов в поток

typedef struct {

    int n_rows;         // Размерность матриц

    double** a;         // Матрица A

    double** b;         // Матрица B

    double** c;         // Матрица результат

    int task_num;       // Номер задачи для потока

    int num_tasks;      // Общее количество задач (потоков)

} ThreadArguments; // ThreadArguments является именем структуры, и объявление завершается точкой с запятой.

void* task(void* argument) {
    ThreadArguments* args = (ThreadArguments*)argument;
    
    int n_rows = args->n_rows; // Размерность матриц (число строк)
    int task_num = args->task_num; // Номер задачи для текущего потока

    // Определение границ строк, которые обрабатывает текущий поток
    int start_row = task_num * (n_rows / args->num_tasks); // Начальная строка для текущего потока
    int end_row = (task_num == args->num_tasks - 1) ? n_rows : (task_num + 1) * (n_rows / args->num_tasks); // Конечная строка для текущего потока

    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < n_rows; j++) {
            args->c[i][j] = args->a[i][j] + args->b[i][j];
        }
    }

    // Завершение работы потока
    pthread_exit(NULL);
}

// Функция для вывода матрицы на экран

void printMatrix(int n, double** matrix) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%lf ", matrix[i][j]);
        }
        printf("\n");

    }
    printf("\n");

}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage: %s <matrix_a_file> <matrix_b_file>\n", argv[0]);
        return 1;

    }

    char* matrix_a_file = argv[1]; // Имя файла для матрицы A

    char* matrix_b_file = argv[2];

    int n, p;

    printf("Enter value of n: ");

    scanf("%d", &n);

    printf("Enter the number of threads (p): ");

    scanf("%d", &p);

    double** a = (double**)malloc(n * sizeof(double*));

    double** b = (double**)malloc(n * sizeof(double*));

    double** c = (double**)malloc(n * sizeof(double*));



    // Выделение памяти для элементов матриц A, B и C
    for (int i = 0; i < n; i++) {
        a[i] = (double*)malloc(n * sizeof(double));
        b[i] = (double*)malloc(n * sizeof(double));
        c[i] = (double*)malloc(n * sizeof(double));
    }

    // Открытие файлов для чтения матриц A и B
    FILE* data_a;
    FILE* data_b; 

    if ((data_a = fopen(matrix_a_file, "r")) == NULL || (data_b = fopen(matrix_b_file, "r")) == NULL) {
        // Вывод сообщения об ошибке в случае неудачи
        printf("Error opening files.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fscanf(data_a, "%lf", &a[i][j]);
            fscanf(data_b, "%lf", &b[i][j]);
        }
    }

    fclose(data_a);
    fclose(data_b);

    printf("n: %d\n", n);
    printf("p: %d\n", p);

    printf("Matrix A:\n");

    printMatrix(n, a);

    printf("Matrix B:\n");

    printMatrix(n, b);


    // Создание и запуск потоков

    pthread_t threads[p];               // Массив идентификаторов потоков

    ThreadArguments arguments[p];       // Массив структур аргументов для каждого потока

    // Инициализация параметров для каждого потока

    for (int i = 0; i < p; i++) {

        arguments[i].n_rows = n;         // Размерность матриц

        arguments[i].a = a;              // Указатель на матрицу A

        arguments[i].b = b;              // Указатель на матрицу B

        arguments[i].c = c;              // Указатель на матрицу C (результат)

        arguments[i].task_num = i;       // Номер задачи для текущего потока

        arguments[i].num_tasks = p;      // Общее количество задач (потоков)

        pthread_create(&threads[i], NULL, task, (void*)&arguments[i]);
    }

    // Ожидание завершения всех потоков
    for (int i = 0; i < p; i++) {

        pthread_join(threads[i], NULL);
    }

    // Вывод результата (матрицы C)
    printf("Result matrix C:\n");
    printMatrix(n, c); // Вывод матрицы C (результата)

    // Освобождение динамической памяти, выделенной для матриц A, B и C
    for (int i = 0; i < n; i++) {
        free(a[i]);
        free(b[i]);
        free(c[i]);

    }

    free(a);
    free(b);
    free(c);

    return 0;
}