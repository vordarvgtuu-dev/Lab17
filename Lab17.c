#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int* full_array(int* ptrarr, int size);
int put_array(int* ptrarr, int size);
void copy_array(int* src, int* dst, int size);

void sort_bubble(int* ptrarr, int n);
void sort_kokteil(int* ptrarr, int n);
void sort_select(int* ptrarr, int n);
void sort_insert(int* ptrarr, int n);

int main() {
    int size;
    int* base_arr, * work_arr;
    clock_t t;
    double elapsed;

    system("chcp 1251 > nul");
    srand((unsigned)time(NULL));

    printf("Введите размер массива (например, 100, 1000 или 10000): ");
    scanf("%d", &size);

    base_arr = (int*)malloc(size * sizeof(int));
    work_arr = (int*)malloc(size * sizeof(int));
    if (base_arr == NULL || work_arr == NULL) {
        puts("Ошибка выделения памяти");
        return -1;
    }

    full_array(base_arr, size);

    if (size <= 20) {
        printf("\nИсходный массив:\n");
        put_array(base_arr, size);
    }

    // 1. Пузырьковая сортировка
    copy_array(base_arr, work_arr, size);
    t = clock();
    sort_bubble(work_arr, size);
    elapsed = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    printf("\n1. Пузырьковая (sort_bubble):    %.6f сек.", elapsed);

    // 2. Шейкерная сортировка
    copy_array(base_arr, work_arr, size);
    t = clock();
    sort_kokteil(work_arr, size);
    elapsed = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    printf("\n2. Шейкерная (sort_kokteil):     %.6f сек.", elapsed);

    // 3. Сортировка выбором
    copy_array(base_arr, work_arr, size);
    t = clock();
    sort_select(work_arr, size);
    elapsed = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    printf("\n3. Выбором (sort_select):        %.6f сек.", elapsed);

    // 4. Сортировка вставками
    copy_array(base_arr, work_arr, size);
    t = clock();
    sort_insert(work_arr, size);
    elapsed = (clock() - t) * 1.0 / CLOCKS_PER_SEC;
    printf("\n4. Вставками (sort_insert):      %.6f сек.\n", elapsed);

    if (size <= 20) {
        printf("\nОтсортированный массив:\n");
        put_array(work_arr, size);
    }

    free(base_arr);
    free(work_arr);
    return 0;
}

// Заполнение массива случайными целыми числами от -100 до 100
int* full_array(int* ptrarr, int size) {
    for (int i = 0; i < size; i++) {
        ptrarr[i] = rand() % 201 - 100;
    }
    return ptrarr;
}

// Вывод массива на экран
int put_array(int* ptrarr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", ptrarr[i]);
    }
    printf("\n");
    return size;
}

// Копирование исходного массива, чтобы все 4 сортировки работали на одинаковых числах
void copy_array(int* src, int* dst, int size) {
    for (int i = 0; i < size; i++) {
        dst[i] = src[i];
    }
}

// а) Пузырьковая сортировка
void sort_bubble(int* ptrarr, int n) {
    int temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (ptrarr[j] > ptrarr[j + 1]) {
                temp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = temp;
            }
        }
    }
}

// б) Шейкерная сортировка (перемешиванием)
void sort_kokteil(int* ptrarr, int n) {
    int left = 0;
    int right = n - 1;
    int temp;

    while (left < right) {
        for (int i = left; i < right; i++) {
            if (ptrarr[i] > ptrarr[i + 1]) {
                temp = ptrarr[i];
                ptrarr[i] = ptrarr[i + 1];
                ptrarr[i + 1] = temp;
            }
        }
        right--;

        for (int i = right; i > left; i--) {
            if (ptrarr[i - 1] > ptrarr[i]) {
                temp = ptrarr[i - 1];
                ptrarr[i - 1] = ptrarr[i];
                ptrarr[i] = temp;
            }
        }
        left++;
    }
}

// в) Сортировка простым выбором
void sort_select(int* ptrarr, int n) {
    int min_idx, temp;
    for (int i = 0; i < n - 1; i++) {
        min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (ptrarr[j] < ptrarr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            temp = ptrarr[i];
            ptrarr[i] = ptrarr[min_idx];
            ptrarr[min_idx] = temp;
        }
    }
}

// г) Сортировка вставками
void sort_insert(int* ptrarr, int n) {
    int temp, j;
    for (int i = 1; i < n; i++) {
        temp = ptrarr[i];
        j = i - 1;
        while (j >= 0 && ptrarr[j] > temp) {
            ptrarr[j + 1] = ptrarr[j];
            j--;
        }
        ptrarr[j + 1] = temp;
    }
}
