#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

// Додає новий товар у кінець файлу
void AddProduct(const string& filename)
{
    ofstream file(filename, ios::app);
    if (!file)
    {
        cout << "Помилка відкриття файлу для запису.\n";
        return;
    }

    string name, shop;
    double price;

    cout << "Назва товару: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, name);
    cout << "Магазин: ";
    getline(cin, shop);
    cout << "Вартість (грн): ";
    cin >> price;

    file << name << "|" << shop << "|" << price << "\n";
    file.close();
    cout << "Товар додано.\n";
}

// Виводить увесь список товарів
void PrintAll(const string& filename)
{
    ifstream file(filename);
    if (!file)
    {
        cout << "Файл порожній або не існує.\n";
        return;
    }

    string line;
    cout << "\nСписок товарів:\n";
    cout << "----------------------------------------\n";
    while (getline(file, line))
    {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        if (p1 != string::npos && p2 != string::npos)
        {
            string name = line.substr(0, p1);
            string shop = line.substr(p1 + 1, p2 - p1 - 1);
            string price = line.substr(p2 + 1);
            cout << "Товар: " << name << ", Магазин: " << shop << ", Ціна: " << price << " грн\n";
        }
    }
    file.close();
}

// Шукає товар за назвою та виводить інформацію
void FindByName(const string& filename)
{
    ifstream file(filename);
    if (!file)
    {
        cout << "Файл порожній або не існує.\n";
        return;
    }

    string searchName;
    cout << "Введіть назву товару: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, searchName);

    bool found = false;
    string line;
    while (getline(file, line))
    {
        size_t p1 = line.find('|');
        if (p1 != string::npos)
        {
            string name = line.substr(0, p1);
            if (name == searchName)
            {
                size_t p2 = line.find('|', p1 + 1);
                string shop = line.substr(p1 + 1, p2 - p1 - 1);
                string price = line.substr(p2 + 1);
                cout << "Знайдено: " << name << ", Магазин: " << shop << ", Ціна: " << price << " грн\n";
                found = true;
            }
        }
    }
    if (!found)
        cout << "Товар з такою назвою не знайдено.\n";
    file.close();
}

int main()
{
    string filename;
    cout << "Введіть ім’я файлу: ";
    cin >> filename;

    int choice;
    do
    {
        cout << "\nМеню:\n";
        cout << "1. Додати товар\n";
        cout << "2. Переглянути весь список\n";
        cout << "3. Знайти товар за назвою\n";
        cout << "0. Вихід\n";
        cout << "Вибір: ";
        cin >> choice;

        switch (choice)
        {
        case 1: AddProduct(filename); break;
        case 2: PrintAll(filename); break;
        case 3: FindByName(filename); break;
        case 0: cout << "Завершення роботи.\n"; break;
        default: cout << "Невірний вибір. Спробуйте ще раз.\n";
        }
    } while (choice != 0);

    return 0;
}
