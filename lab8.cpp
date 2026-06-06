#include <iostream>
#include <fstream>
#include <deque>
#include <list>
#include <set>
#include <unordered_set>
#include <algorithm>
#include <string>

using namespace std;

// Класс "Книга"
class Book {
private:
    string author;
    string title;
    string publisher;
    int year;
    int pages;

public:
    // Конструкторы
    Book() : author(""), title(""), publisher(""), year(0), pages(0) {}

    Book(const string& a, const string& t, const string& p, int y, int pg)
            : author(a), title(t), publisher(p), year(y), pages(pg) {}

    Book(const Book& other) = default;
    Book(Book&& other) noexcept = default;

    Book& operator=(const Book& other) = default;
    Book& operator=(Book&& other) noexcept = default;

    // Для set: оператор сравнения по названию (как в ЛР4)
    bool operator<(const Book& other) const {
        return title < other.title;
    }

    // Для unordered_set: оператор равенства
    bool operator==(const Book& other) const {
        return author == other.author &&
               title == other.title &&
               publisher == other.publisher &&
               year == other.year &&
               pages == other.pages;
    }

    // Геттеры (нужны для хеш-функции)
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    string getPublisher() const { return publisher; }
    int getYear() const { return year; }
    int getPages() const { return pages; }

    // Дружественная функция для вывода в поток
    friend ostream& operator<<(ostream& os, const Book& b);
};

// Перегрузка оператора <<
ostream& operator<<(ostream& os, const Book& b) {
    os << "\"" << b.title << "\" | " << b.author << " | "
       << b.publisher << " | " << b.year << " | " << b.pages << " стр.";
    return os;
}

// Хеш-функция для unordered_set
struct BookHash {
    size_t operator()(const Book& book) const {
        // Комбинируем хеши всех полей
        size_t h1 = hash<string>()(book.getTitle());
        size_t h2 = hash<string>()(book.getAuthor());
        size_t h3 = hash<string>()(book.getPublisher());
        size_t h4 = hash<int>()(book.getYear());
        size_t h5 = hash<int>()(book.getPages());

        // XOR с битовым сдвигом для лучшего распределения
        return h1 ^ (h2 << 1) ^ (h3 << 2) ^ (h4 << 3) ^ (h5 << 4);
    }
};

int main() {
    ifstream infile("input.txt");
    ofstream outfile("output.txt");

    if (!infile) {
        cerr << "Error: Failed to open input.txt" << endl;
        return 1;
    }

    deque<Book> originalDeque;
    string author, title, publisher;
    int year, pages;

    // Чтение данных из файла
    while (getline(infile, author)) {
        if (!getline(infile, title)) break;
        if (!getline(infile, publisher)) break;
        if (!(infile >> year >> pages)) break;
        infile.ignore(); // игнорируем перевод строки после чисел

        originalDeque.push_back(Book(author, title, publisher, year, pages));
    }

    infile.close();

    // ==================== ЧАСТЬ 1: ПОВТОРЕНИЕ ЛР4 ====================

    // 1. Вывод исходного контейнера (deque)
    outfile << "=== Source container (deque) ===\n";
    for (const auto& book : originalDeque)
        outfile << book << "\n";

    // 2. Копирование deque -> list с помощью std::copy
    list<Book> copiedList;
    copy(originalDeque.begin(), originalDeque.end(), back_inserter(copiedList));

    // 3. Сортировка исходного контейнера (deque) по названию
    sort(originalDeque.begin(), originalDeque.end());

    outfile << "\n=== The original container after sorting by name ===\n";
    for (const auto& book : originalDeque)
        outfile << book << "\n";

    // 4. Вывод скопированного контейнера (list)
    outfile << "\n=== Copied container (list) ===\n";
    for (const auto& book : copiedList)
        outfile << book << "\n";

    // ==================== ЧАСТЬ 2: НОВОЕ ДЛЯ ЛР8 ====================

    // 5. Контейнер set (автоматическая сортировка по названию)
    set<Book> bookSet;
    for (const auto& book : originalDeque) {
        bookSet.insert(book);
    }

    outfile << "\n=== Set container (automatically sorted by title) ===\n";
    for (const auto& book : bookSet) {
        outfile << book << "\n";
    }

    // 6. Контейнер unordered_set (хеш-таблица, порядок не гарантирован)
    unordered_set<Book, BookHash> bookUnorderedSet;
    for (const auto& book : originalDeque) {
        bookUnorderedSet.insert(book);
    }

    outfile << "\n=== Unordered_set container (hash table, no specific order) ===\n";
    for (const auto& book : bookUnorderedSet) {
        outfile << book << "\n";
    }

    // 7. Демонстрация поиска в set
    if (!originalDeque.empty()) {
        const Book& searchBook = originalDeque.front();
        outfile << "\n=== Search in set ===\n";
        auto it = bookSet.find(searchBook);
        if (it != bookSet.end()) {
            outfile << "Found: " << *it << "\n";
        } else {
            outfile << "Book not found in set\n";
        }
    }

    // 8. Демонстрация поиска в unordered_set
    if (!originalDeque.empty()) {
        const Book& searchBook = originalDeque.front();
        outfile << "\n=== Search in unordered_set ===\n";
        auto it = bookUnorderedSet.find(searchBook);
        if (it != bookUnorderedSet.end()) {
            outfile << "Found: " << *it << "\n";
        } else {
            outfile << "Book not found in unordered_set\n";
        }
    }

    // 9. Статистика по контейнерам
    outfile << "\n=== Container statistics ===\n";
    outfile << "Deque size: " << originalDeque.size() << "\n";
    outfile << "List size: " << copiedList.size() << "\n";
    outfile << "Set size: " << bookSet.size() << "\n";
    outfile << "Unordered_set size: " << bookUnorderedSet.size() << "\n";

    outfile.close();

    cout << "Ready! The result is in output.txt" << endl;

    return 0;
}