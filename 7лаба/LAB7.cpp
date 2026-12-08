#include "Library.h"
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

void printBooks(const vector<Book>& v) {
    if (v.empty()) { cout << "  Нічого не знайдено\n"; return; }
    for (size_t i = 0; i < v.size(); ++i) cout << "  " << v[i] << endl;
}

// Додавання книг із багаторядкового тексту; кожен рядок обробляється окремо
void addFromText(Library& lib, const string& text) {
    istringstream data(text);
    string line;
    while (getline(data, line)) {
        if (trim(line).empty()) continue;
        try {
            istringstream one(line);
            Book b;
            one >> b;
            lib.addBook(b);
            cout << "Додано: " << b << endl;
        }
        catch (const out_of_range& e) { cout << "[out_of_range] " << e.what() << " (рядок: " << line << ")" << endl; }
        catch (const invalid_argument& e) { cout << "[invalid_argument] " << e.what() << " (рядок: " << line << ")" << endl; }
    }
}

void menu(Library& lib) {
    string line;
    while (true) {
        cout << "\nМеню: 1 - нове надходження, 2 - списати книгу, 3 - пошук за автором,\n"
            "      4 - пошук за роком, 5 - показати каталог, 0 - вихід\nВаш вибір: ";
        if (!getline(cin, line)) break;
        line = trim(line);
        if (line == "0") break;
        try {
            if (line == "1") {
                cout << "Введіть «Автор;Назва;Рік»: ";
                string s; getline(cin, s);
                istringstream is(s);
                Book b;
                if (is >> b) { lib.addBook(b); cout << "Додано: " << b << endl; }
                else cout << "Порожній рядок, нічого не додано\n";
            }
            else if (line == "2") {
                string a, t;
                cout << "Автор: ";  getline(cin, a);
                cout << "Назва: ";  getline(cin, t);
                cout << (lib.removeBook(a, t) ? "Книгу списано\n" : "Такої книги в каталозі немає\n");
            }
            else if (line == "3") {
                string a;
                cout << "Автор: "; getline(cin, a);
                printBooks(lib.findByAuthor(a));
            }
            else if (line == "4") {
                string s; int y;
                cout << "Рік видання: "; getline(cin, s);
                istringstream ys(s);
                if (ys >> y) printBooks(lib.findByYear(y));
                else cout << "Некоректний рік\n";
            }
            else if (line == "5") {
                lib.print(cout);
            }
            else {
                cout << "Невідомий пункт меню\n";
            }
        }
        catch (const exception& e) { cout << "[помилка] " << e.what() << endl; }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    Library lib;

    cout << "=== 1. Нові надходження (комплект 1) ===\n";
    addFromText(lib,
        "Шевченко Т.Г.;Кобзар;1840\n"
        "Шевченко Т.Г.;Гайдамаки;1841\n"
        "Шевченко Т.Г.;Катерина;1838\n"
        "Франко І.Я.;Захар Беркут;1883\n"
        "Франко І.Я.;Мойсей;1905\n"
        "Коцюбинський М.М.;Тіні забутих предків;1911\n"
        "Українка Леся;Лісова пісня;1911\n"
        "Нечуй-Левицький І.С.;Кайдашева сім'я;1879\n");
    cout << "Усього записів у каталозі: " << lib.size() << endl;
    cout << "Каталог (за автором):\n";
    lib.print(cout);

    cout << "\n=== 2. Пошук за автором ===\n";
    cout << "Автор «Шевченко Т.Г.» (книг: " << lib.countByAuthor("Шевченко Т.Г.") << "):\n";
    printBooks(lib.findByAuthor("Шевченко Т.Г."));
    cout << "Автор «Невідомий А.А.»:\n";
    printBooks(lib.findByAuthor("Невідомий А.А."));

    cout << "\n=== 3. Пошук за роком видання ===\n";
    cout << "Рік 1911 (книг: " << lib.countByYear(1911) << "):\n";
    printBooks(lib.findByYear(1911));
    cout << "Рік 1500:\n";
    printBooks(lib.findByYear(1500));

    cout << "\n=== 4. Списання книг ===\n";
    cout << "Списати «Гайдамаки» (Шевченко Т.Г.): "
        << (lib.removeBook("Шевченко Т.Г.", "Гайдамаки") ? "списано" : "не знайдено") << endl;
    cout << "Списати «Гайдамаки» ще раз: "
        << (lib.removeBook("Шевченко Т.Г.", "Гайдамаки") ? "списано" : "не знайдено") << endl;
    lib.addBook(Book("Шевченко Т.Г.", "Кобзар", 1840));   // другий примірник
    cout << "Примірників «Кобзар» після нового надходження: "
        << lib.countCopies("Шевченко Т.Г.", "Кобзар") << endl;
    lib.removeBook("Шевченко Т.Г.", "Кобзар");
    cout << "Примірників «Кобзар» після списання одного: "
        << lib.countCopies("Шевченко Т.Г.", "Кобзар") << endl;
    cout << "Усього записів у каталозі: " << lib.size() << endl;

    cout << "\n=== 5. Нові надходження (комплект 2, з некоректними рядками) ===\n";
    addFromText(lib,
        "Гончар О.Т.;Собор;1968\n"
        "Стельмах М.П.;Хліб і сіль;1959\n"
        "Гончар О.Т.;Прапороносці;1946\n"
        "Невідомий автор без року\n"
        "Тест Т.Т.;Книга з майбутнього;3000\n"
        ";Книга без автора;2000\n"
        "Тест Т.Т.;Книга;abc\n");
    cout << "Автор «Гончар О.Т.»:\n";
    printBooks(lib.findByAuthor("Гончар О.Т."));
    cout << "Рік 1968:\n";
    printBooks(lib.findByYear(1968));
    cout << "Усього записів у каталозі: " << lib.size() << endl;

    cout << "\n=== 6. Виняткові ситуації ===\n";
    try { Book b("Шевченко Т.Г.", "", 1840); }
    catch (const invalid_argument& e) { cout << "[invalid_argument] " << e.what() << endl; }
    try { Book b("Шевченко Т.Г.", "Кобзар", 1000); }
    catch (const out_of_range& e) { cout << "[out_of_range] " << e.what() << endl; }

    cout << "\n=== 7. Інтерактивний режим ===";
    menu(lib);
    cout << "\nКінець роботи. Записів у каталозі: " << lib.size() << endl;
    return 0;
}
