#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <iomanip>

using namespace std;

constexpr size_t N = 5; // Константа времени компиляции

// 1. Структура Order (Тема 9)
struct Order {
    string title;     // название (без пробелов)
    int quantity;     // количество (>= 0)
    double price;     // цена за единицу (> 0)
};

// 2. Чтение из файла (Тема 7: ifstream, проверка открытия; Тема 10: C-строка)
bool readOrdersFromFile(const char* filename, Order orders[], size_t maxCount, size_t& count) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        return false; // Ошибка открытия до чтения, массив не заполняется
    }

    count = 0; // Тип size_t исключает отрицательные индексы и переполнение (Тема 1)
    string title;
    int qty;
    double price;

    // Контроль выхода за границы массива N (Темы 2, 5)
    while (count < maxCount && (fin >> title >> qty >> price)) {
        if (qty >= 0 && price > 0.0) {
            orders[count++] = { title, qty, price };
        }
    }
    return true;
}

// 3. Общая сумма заказов (Тема 7: приём Order*, size_t)
double calculateTotalSum(const Order* orders, size_t count) {
    if (!orders) return 0.0; // Защита от nullptr (отсутствие UB)

    double sum = 0.0;
    for (size_t i = 0; i < count; ++i) {
        sum += orders[i].quantity * orders[i].price;
    }
    return sum;
}

// 4. Сортировка пузырьком по убыванию стоимости (Темы 3, 11)
// Сложность: O(n^2) в худшем/среднем, O(n) в лучшем (с флагом swapped); память O(1).
// Выбор: проста, эффективна для малых статических массивов.
// Равная стоимость: строгое сравнение (<) сохраняет исходный порядок (устойчивая).
void sortOrdersDesc(Order* orders, size_t count) {
    if (!orders || count < 2) return; // Граничный случай

    for (size_t i = 0; i < count - 1; ++i) {
        bool swapped = false;
        for (size_t j = 0; j < count - 1 - i; ++j) {
            double currTotal = orders[j].quantity * orders[j].price;
            double nextTotal = orders[j + 1].quantity * orders[j + 1].price;
            if (currTotal < nextTotal) {
                Order temp = orders[j];
                orders[j] = orders[j + 1];
                orders[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

// 5. Вывод в файл (имя файла — std::string)
bool writeOrdersToFile(const string& filename, const Order* orders, size_t count) {
    ofstream fout(filename);
    if (!fout.is_open()) return false;

    fout << fixed << setprecision(2);
    for (size_t i = 0; i < count; ++i) {
        double total = orders[i].quantity * orders[i].price;
        fout << orders[i].title << " " << orders[i].quantity << " "
            << orders[i].price << " " << total << "\n";
    }
    return true;
}

int main() {
    setlocale(LC_ALL, "Russian");

    const char* inFile = "orders_in.txt";    // C-строка (Тема 10)
    string outFile = "orders_out.txt";       // std::string (Тема 10)

    // Генерация тестового файла
    ofstream(inFile) << "Ноутбук 2 55000.50\nМышь 5 1200.00\nКлавиатура 3 3500.00\nКабель 5 1200.00\n";

    Order orders[N];
    size_t actualCount = 0;

    // Разница sizeof массива и указателя (Тема 7)
    Order* ptr = orders; // Явный array-to-pointer decay
    cout << "sizeof(orders) = " << sizeof(orders) << " байт, sizeof(ptr) = " << sizeof(ptr) << " байт\n";

    if (!readOrdersFromFile(inFile, orders, N, actualCount)) {
        cerr << "Ошибка открытия файла '" << inFile << "' (длина имени: " << strlen(inFile) << ")\n";
        return 1;
    }

    // Вызов с явным array-to-pointer decay: передаём orders, а не &orders[0]
    cout << fixed << setprecision(2) << "Прочитано заказов: " << actualCount
        << "\nОбщая сумма: " << calculateTotalSum(orders, actualCount) << " руб.\n";

    sortOrdersDesc(orders, actualCount);

    if (writeOrdersToFile(outFile, orders, actualCount)) {
        cout << "Результат записан в '" << outFile << "'.\n";
    }
    else {
        cerr << "Ошибка записи в файл.\n";
        return 1;
    }

    return 0;
}
