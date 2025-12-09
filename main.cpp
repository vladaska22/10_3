#include <iostream>
#include "Student.h" // Тепер ми підключаємо наш власний заголовок!

using namespace std;

// УВАГА: Рядок SetConsoleCP/SetConsoleOutputCP видалено,
// оскільки він створює проблеми в CLion (особливо на Linux/macOS) і вимагає Windows.h.
// CLion, як правило, добре працює з кирилицею в UTF-8.

int main()
{
    // SetConsoleCP(1251); SetConsoleOutputCP(1251); // ВИДАЛЕНО

    int N = 0;
    Student* p = nullptr;
    char filename[100];
    int menuItem;

    do {
        cout << "\n\n=== МЕНЮ (Лабораторна 10.3) ===" << endl;
        cout << " [1] - Введення даних (створити новий масив)" << endl;
        cout << " [2] - Вивід таблиці" << endl;
        cout << " [3] - Фізичне сортування" << endl;
        cout << " [4] - Індексне впорядкування" << endl;
        cout << " [5] - Варіант 22 (Аналіз успішності)" << endl;
        cout << " [6] - Записати у файл" << endl;
        cout << " [7] - Зчитати з файлу" << endl;
        cout << " [8] - Видалити елемент" << endl;
        cout << " [0] - Вихід" << endl;
        cout << "Ваш вибір: ";
        if (!(cin >> menuItem)) {
            // Обробка невірних даних (якщо ввели літери)
            cin.clear();
            cin.ignore(10000, '\n');
            menuItem = -1; // Призначаємо невідомий пункт
        }


        switch (menuItem) {
        case 1:
            if (p != nullptr) delete[] p; // Чистимо, якщо вже був
            Create(p, N); // p та N передаються за посиланням!
            break;
        case 2:
            if (p) Print(p, N);
            else cout << "Масив порожній! Оберіть [1] або [7] спочатку." << endl;
            break;
        case 3:
            if (p) Sort(p, N);
            else cout << "Масив порожній!" << endl;
            break;
        case 4:
            if (p) {
                int* idx = IndexSort(p, N);
                PrintIndexSorted(p, idx, N);
                delete[] idx;
            } else cout << "Масив порожній!" << endl;
            break;
        case 5:
            if (p) ProcessVariant22(p, N);
            else cout << "Масив порожній!" << endl;
            break;
        case 6:
            if (p) {
                cin.ignore();
                cout << "Введіть назву файлу (наприклад data.bin): ";
                cin.getline(filename, 99);
                SaveToFile(p, N, filename);
            } else cout << "Масив порожній!" << endl;
            break;
        case 7:
            cin.ignore();
            cout << "Введіть назву файлу: ";
            cin.getline(filename, 99);
            LoadFromFile(p, N, filename); // p та N передаються за посиланням!
            break;
        case 8:
            if (p && N > 0) {
                int idx;
                cout << "Введіть номер студента для видалення (1-" << N << "): ";
                cin >> idx;
                Remove(p, N, idx - 1); // Передаємо індекс (0..N-1)
            } else {
                cout << "Масив порожній або неініціалізований!" << endl;
            }
            break;
        case 0:
            cout << "Вихід з програми. До побачення!" << endl;
            break;
        default:
            cout << "Невідома команда. Спробуйте ще раз." << endl;
        }
    } while (menuItem != 0);

    // Очищення пам'яті при виході
    if (p) delete[] p;
    return 0;
}