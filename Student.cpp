#include "Student.h"
#include <fstream>
#include <cstring>
#include <iomanip>
#include <algorithm>

using namespace std;

// Функція введення даних (case 1)
void Create(Student*& p, int& N) {
    cout << "Введіть кількість студентів N: ";
    cin >> N;

    // Виділення нової пам'яті
    p = new Student[N];

    for (int i = 0; i < N; ++i) {
        cout << "\nСтудент #" << i + 1 << endl;
        cin.ignore();
        cout << "Прізвище: "; cin.getline(p[i].surname, 29);
        cout << "Курс: "; cin >> p[i].course;
        cin.ignore();
        cout << "Спеціальність: "; cin.getline(p[i].specialty, 29);
        cout << "Оцінка (Фізика): "; cin >> p[i].physics_grade;
        cout << "Оцінка (Математика): "; cin >> p[i].math_grade;
        cout << "Оцінка (Інформатика): "; cin >> p[i].informatics_grade;
    }
}

// Функція виводу таблиці (case 2)
void Print(Student* p, int N) {
    cout << "\n==========================================================================================================================" << endl;
    cout << "| # | Прізвище                      | Курс | Спеціальність                 | Фізика | Математика | Інформатика | Сер. бал |" << endl;
    cout << "---------------------------------------------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < N; ++i) {
        double avg = (p[i].physics_grade + p[i].math_grade + p[i].informatics_grade) / 3.0;
        cout << "| " << setw(1) << i + 1
             << " | " << setw(29) << left << p[i].surname
             << " | " << setw(4) << p[i].course
             << " | " << setw(29) << left << p[i].specialty
             << " | " << setw(6) << p[i].physics_grade
             << " | " << setw(10) << p[i].math_grade
             << " | " << setw(11) << p[i].informatics_grade
             << " | " << setw(8) << fixed << setprecision(2) << avg << " |" << endl;
    }
    cout << "============================================================================================================================" << endl;
}

// Функція фізичного сортування за прізвищем (case 3)
void Sort(Student* p, int N) {
    for (int i = 0; i < N - 1; ++i) {
        for (int j = 0; j < N - 1 - i; ++j) {
            if (strcmp(p[j].surname, p[j + 1].surname) > 0) {
                swap(p[j], p[j + 1]);
            }
        }
    }
    cout << "\nМасив фізично відсортовано за прізвищем." << endl;
}

// Функція індексного сортування (case 4)
int* IndexSort(Student* p, int N) {
    int* idx = new int[N];
    for (int i = 0; i < N; ++i) idx[i] = i;

    for (int i = 0; i < N - 1; ++i) {
        for (int j = 0; j < N - 1 - i; ++j) {
            // Порівнюємо прізвища, використовуючи індекси
            if (strcmp(p[idx[j]].surname, p[idx[j + 1]].surname) > 0) {
                swap(idx[j], idx[j + 1]);
            }
        }
    }
    return idx;
}

// Функція виводу індексно відсортованої таблиці (частина case 4)
void PrintIndexSorted(Student* p, int* idx, int N) {
    cout << "\n--- ІНДЕКСНО ВПОРЯДКОВАНА ТАБЛИЦЯ ---" << endl;
    cout << "\n==================================================================================================================================================" << endl;
    cout << "| # | Прізвище                      | Курс | Спеціальність                 | Фізика | Математика | Інформатика | Сер. бал |" << endl;
    cout << "--------------------------------------------------------------------------------------------------------------------------------------------------" << endl;

    for (int k = 0; k < N; ++k) {
        int i = idx[k]; // Отримуємо індекс відсортованого студента
        double avg = (p[i].physics_grade + p[i].math_grade + p[i].informatics_grade) / 3.0;
        cout << "| " << setw(1) << k + 1
             << " | " << setw(29) << left << p[i].surname
             << " | " << setw(4) << p[i].course
             << " | " << setw(29) << left << p[i].specialty
             << " | " << setw(6) << p[i].physics_grade
             << " | " << setw(10) << p[i].math_grade
             << " | " << setw(11) << p[i].informatics_grade
             << " | " << setw(8) << fixed << setprecision(2) << avg << " |" << endl;
    }
    cout << "==================================================================================================================================================" << endl;
}

// Функція обробки Варіанту 22: Аналіз успішності (case 5)
void ProcessVariant22(Student* p, int N) {
    int excellent_count = 0;
    int good_and_excellent_count = 0;

    for (int i = 0; i < N; ++i) {
        // Умова 1: всі оцінки '5' (відмінники)
        if (p[i].physics_grade == 5 && p[i].math_grade == 5 && p[i].informatics_grade == 5) {
            excellent_count++;
        }
        // Умова 2: всі оцінки '4' або '5' (хорошисти та відмінники)
        if (p[i].physics_grade >= 4 && p[i].math_grade >= 4 && p[i].informatics_grade >= 4) {
            good_and_excellent_count++;
        }
    }

    cout << "\n=== РЕЗУЛЬТАТ АНАЛІЗУ УСПІШНОСТІ (Варіант 22) ===" << endl;
    cout << "Кількість студентів-відмінників (всі '5'): " << excellent_count << endl;
    cout << "Кількість студентів-хорошистів та відмінників (всі '4' або '5'): " << good_and_excellent_count << endl;
}


// Функція запису у бінарний файл (case 6)
void SaveToFile(Student* p, int N, const char* filename) {
    ofstream f(filename, ios::binary | ios::out);
    if (!f.is_open()) {
        cerr << "Помилка відкриття файлу для запису!" << endl;
        return;
    }
    // Спочатку записуємо розмір N, потім сам масив
    f.write((char*)&N, sizeof(int));
    f.write((char*)p, N * sizeof(Student));
    f.close();
    cout << "Дані успішно записано у файл: " << filename << endl;
}

// Функція зчитування з бінарного файлу (case 7)
void LoadFromFile(Student*& p, int& N, const char* filename) {
    ifstream f(filename, ios::binary | ios::in);
    if (!f.is_open()) {
        cerr << "Помилка відкриття файлу для читання!" << endl;
        return;
    }

    // Зчитуємо розмір N
    f.read((char*)&N, sizeof(int));

    // Якщо пам'ять вже виділена, чистимо її перед новим виділенням
    if (p != nullptr) delete[] p;

    // Виділяємо нову пам'ять для масиву
    p = new Student[N];

    // Зчитуємо масив
    f.read((char*)p, N * sizeof(Student));
    f.close();
    cout << "Дані (" << N << " студентів) успішно зчитано з файлу: " << filename << endl;
}

// Функція видалення елемента (case 8)
void Remove(Student*& p, int& N, int index_to_remove) {
    if (index_to_remove < 0 || index_to_remove >= N) {
        cout << "Помилковий індекс!" << endl;
        return;
    }

    // 1. Створюємо новий, менший масив
    Student* new_p = new Student[N - 1];

    // 2. Копіюємо елементи до індексу видалення
    for (int i = 0; i < index_to_remove; ++i) {
        new_p[i] = p[i];
    }

    // 3. Копіюємо елементи після індексу видалення
    for (int i = index_to_remove + 1; i < N; ++i) {
        new_p[i - 1] = p[i];
    }

    // 4. Звільняємо стару пам'ять та оновлюємо вказівник
    delete[] p;
    p = new_p;
    N--; // Зменшуємо розмір

    cout << "Студента №" << index_to_remove + 1 << " видалено. Новий розмір: " << N << endl;
}