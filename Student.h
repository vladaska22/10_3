#pragma once
#include <iostream>

using namespace std;

// Структура для зберігання даних студента
struct Student {
    char surname[30];
    int course;
    char specialty[30];
    int physics_grade;
    int math_grade;
    int informatics_grade;
};

// Прототипи функцій (оголошення)
void Create(Student*& p, int& N);
void Print(Student* p, int N);
void Sort(Student* p, int N);
int* IndexSort(Student* p, int N);
void PrintIndexSorted(Student* p, int* idx, int N);
void ProcessVariant22(Student* p, int N); // Ваш варіант 22 (Аналіз успішності)
void SaveToFile(Student* p, int N, const char* filename);
void LoadFromFile(Student*& p, int& N, const char* filename);
void Remove(Student*& p, int& N, int index_to_remove);