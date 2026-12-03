#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

void product(float** vectors, int n){//Функция, которая считает скалярное произведение всех из 6-ти векторов попарно

    FILE* result = fopen("result.txt", "w");//Создание файла

    if (result == NULL) {
        printf("Ошибка создания results.txt!\n");
        return;
    }// Проверка открытия файлa

    for(int s = 0; s < 6; s++){
        fprintf(result, "Координаты %d вектора:", s+1);
        for(int d = 0; d < n; d++){
            fprintf(result, " %f ", vectors[s][d]);
        }
        fprintf(result, "\n\n");
    }

    for(int i = 0; i < 6; i++){//Выбираем 1-й вектор
        for(int j = i; j < 6; j++){//Выбираем 2-й вектор
            float a = 0.0;
            for (int l = 0; l < n; l++){//Их произведение
                float b;
                b = vectors[i][l] * vectors[j][l];
                a = a + b;
            }
            int v_1 = i + 1;
            int v_2 = j + 1;
            fprintf(result, "Произведение %d и %d векторов: %f\n\n", v_1, v_2, a);
        }
    }
    fclose(result);
}

float random_float(void) {//Функция для рандомного числа [0;1)
    return (float)rand() / ((float)RAND_MAX + 1.0);
}

int main(void){
    srand((unsigned)time(NULL));

    int n;
    printf("Размерность векторного пространства: \n");
    scanf("%d", &n);
    if (n <= 0) {
        printf("Неверно!");
        return 1;
    }

    float **vectors = (float**)malloc(6 * sizeof(float*));//Выделение массива памяти для 6-ти строк матрицы
    
    if (vectors == NULL) {
        printf("Ошибка памяти!\n");
        return 1;
    }

    for (int i = 0; i < 6; i++) {
        vectors[i] = (float*)malloc(n * sizeof(float));//Выделение памяти под строки в матрице
        if (vectors[i] == NULL) {
            printf("Ошибка памяти!\n");

            for (int e = 0; e < i; e++) {
                free(vectors[e]);
            }

        free(vectors);
        return 1;
        }
    }

    for(int i = 0; i < 6; i++){
        for(int j = 0; j < n; j++){

            float z = -1.0;
            vectors[i][j] =pow(z, (float)rand()) * (float)rand() * random_float();//Рандомное значение координаты вектора
        }
    }

    product(vectors, n);

    for (int i = 0; i < 6; i++) {//Освобождение памяти для строк
        free(vectors[i]);
    }
    free(vectors);//Освобождение массива памяти

    return 0;
}
