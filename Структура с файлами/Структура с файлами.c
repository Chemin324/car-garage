#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include<Windows.h>
#include <stdlib.h>
#include <string.h>
struct Car {
	char brand[50];
	int year;
	int horspower;
};
void print_car(struct Car* arr, int size);//прототип функции для вывода машин 
struct Car* find_Max(struct Car* arr, int size);//прототип для поиска максимума 
struct Car* find_Min(struct Car* arr, int size);//прототип для поиска минимума 
void new_Car(struct Car** arr, int* size);//прототип для добовления новой машины
void save_file(struct Car* arr, int size);//прототип функции для сохранения в файл
void load_file(struct Car** arr, int *size);//прототип функции для загрузки из файла
void delet_car(struct Car** arr, int* size);//прототип для удаления

int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	int size = 0;
	struct Car* garage = NULL;
	int number = 0;//переменая для выбора
	int posishen = 0;
	do {
		printf("\tМеню\n1.Вывод машины.\n2.Вывод самой сильной машины\n3.Вывод самой слабой машины\n4.Вывод всех машин\n5.Удаление автомобиля\n6.Сохранение в файл\n7.Взятие из файла\n-1.Выход из программы.\n");
		scanf("%d", &number);
		switch (number) {//выбор
		case 1:
			new_Car(&garage, &size);
			break;
		case 2: {//Действие при цифре два
			if (size == 0) {
				printf("Гараж пуст\n");
				break;
			}
			struct Car* max_ptr = find_Max(garage, size);//объявляем для вывода из функции структуры 
			posishen = max_ptr - garage;
			printf("Самая мощная машина под номером %d c маркой %s, %d года ее мощность %d л.с.\n", posishen + 1, max_ptr->brand, max_ptr->year, max_ptr->horspower);
			break;
		}
		case 3: {
			if (size == 0) {
				printf("Гараж пуст\n");
				break;
			}
			struct Car* min_ptr = find_Min(garage, size);//объявляем для вывода из функции структуры 
			posishen = min_ptr - garage;
			printf("Самая слабая машина под номером %d c маркой %s, %d года ее мощность %d л.с.\n", posishen + 1, min_ptr->brand, min_ptr->year, min_ptr->horspower);
			break;
		}
		case 4:
			if (size == 0) {
				printf("Гараж пуст\n");
				break;
			}
			print_car(garage, size);
			break;
		case 5:
			if (size == 0) {
				printf("Гараж пуст\n");
				break;
			}
			delet_car(&garage, &size);
			break;
		case 6:
			if (size == 0) {
				printf("Гараж пуст\n");
				break;
			}
			save_file(garage, size);
			break;
		case 7:
			load_file(&garage, &size);
			break;
		case -1://При вводе нуля выходит из программы 
			printf("Програма завершена");
			break;
		default:
			printf("Выбор неверный\n");
			while (getchar() != '\n');
			break;
		}
	} while (number != -1);
	free(garage);
	garage = NULL;
	return 0;
}

struct Car* find_Max(struct Car* arr, int size) {
	if (arr == NULL || size == 0) {
		printf("Сначала заполните машины");
		return NULL;
	}
	struct Car* max = arr;
	for (int i = 0; i < size; i++) {
		if ((arr + i)->horspower > max->horspower) {
			max = arr + i;
		}
	}return max;
}
struct Car* find_Min(struct Car* arr, int size) {
	if (arr == NULL || size == 0) {
		printf("Сначала заполните машины");
		return NULL;
	}
	struct Car* min = arr;
	for (int i = 1; i < size; i++) {
		if ((arr + i)->horspower < min->horspower) {
			min = arr + i;
		}
	}return min;
}
void new_Car(struct Car** arr, int* size) {
	struct Car* time = (struct Car*)realloc(*arr, (*size + 1) * sizeof(struct Car));//Выделение памяти дял нового автомобиля 
	if (time == NULL) {//проверка выдеклилась ли память
		printf("Неудалось выделить память");
	}
	else {
		*arr = time;//подставляем новую переменую в стврую 
		int correctInput = 0;
		printf("Введите марку автомобиля №%d:",*size+1);
		scanf("%s", (*arr)[*size].brand);
		while (!correctInput) {
			printf("Введите год автомобиля №%d:",*size+1);
			scanf("%d", &(*arr)[*size].year);
			if ((*arr)[*size].year <= 1900 || (*arr)[*size].year >= 2027) {
				printf("Неверный ввод введите заново\n");
				while (getchar() != '\n');
			}
			else {
				correctInput = 1;
			}
		}
		correctInput = 0;
		while (!correctInput) {
			printf("Введите мощность автомобиля №%d:",*size+1);
			scanf("%d", &(*arr)[*size].horspower);
			if ((*arr)[*size].horspower <= 0) {
				printf("Неверный ввод введите заново\n");
				while (getchar() != '\n');
			}
			else {
				correctInput = 1;
				(*size)++;
			}
		}

	}
}
void save_file(struct Car* arr, int size) {
	FILE* file = fopen("garage.txt", "w");//открытия файла для записи 
	if (file == NULL) {//Проверка открылся ли файл 
		printf("Файл не открыт\n");
		return;
	}
	for (int i = 0; i < size; i++) {//если файл открылся записываем туда все ммашины 
		fprintf(file, "%s %d %d\n", arr[i].brand, arr[i].year, arr[i].horspower);
	}
	fclose(file);//закрываем файл
	file = NULL;//очищаем переменую 
}
void load_file(struct Car** arr, int *size) {
	FILE* file = fopen("garage.txt", "r");//открытие файла для чтение из него 
	if (file == NULL) {//проверка на открытие файла 
		printf("Файл не открыт\n");
		return;
	}
	int count = 0;
	char brand[50];
	int year = 0;
	int horspower = 0;
	while (fscanf(file, "%s %d %d", brand, &year, &horspower) == 3) {
		count++;
	}
	*arr = (struct Car*)malloc(count * sizeof(struct Car));
	if (*arr == NULL) {
		printf("Память не выделена");
		fclose(file);
		return;
	}
	rewind(file);
	for (int i = 0; i < count; i++) {//вывод из файла ели файл открыт 
		fscanf(file, "%s %d %d", (*arr)[i].brand, &(*arr)[i].year, &(*arr)[i].horspower);
	}
	*size = count;
	printf("Гараж успешно загружен.\n");
	fclose(file);//закрытие файла 
	file = NULL;//очистка переменной под файл 
}
void print_car(struct Car* arr, int size) {
	for (int i = 0; i < size; i++) {//проход по каждой машине и написание ее 
		printf("Марка автомобиля №%d: %s\n", i + 1, arr[i].brand);
		printf("Год выпуска автомобиля №%d: %d\n", i + 1, arr[i].year);
		printf("мощность автомобиля №%d: %d\n\n", i + 1, arr[i].horspower);
	}
}
void delet_car(struct Car** arr, int* size) {
	if (*size == 0) {
		printf("Гараж пуст");
		return;
	}
	int index = 0;
	int correctInput = 0;
	for (int i = 0; i < *size; i++) {//проход по каждой машине 
		printf("Марка автомобиля №%d: %s\n", i + 1, (*arr)[i].brand);
	}
	while (!correctInput) {
		printf("Введите номер машины дял удаления c 1-%d ", *size);
		scanf("%d", &index);
		if (index<1 || index>*size) {
			printf("Ввод неправильный\n");
		}
		else {
			correctInput = 1;
		}
	}
	int target = index - 1;
	for (int i = target; i < *size - 1; i++) {
		(*arr)[i] = (*arr)[i + 1];
	}
	(*size)--;
	struct Car* temp = (struct Car*)realloc(*arr, *size * sizeof(struct Car));
	if (temp != NULL||*size==0) {
		*arr = temp;
	}
	printf("Машина успешно удалена\n");
}