#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include <map>
#include <vector>

// Предикат-функтор: чи видано книгу в заданому році (для алгоритмів STL)
struct SameYear {
    int year;
    explicit SameYear(int y) : year(y) {}
    bool operator()(const std::pair<const std::string, Book>& rec) const {
        return rec.second.getYear() == year;
    }
};

// Облік книг бібліотеки. Контейнер multimap: ключ – автор, значення – книга.
// Один автор (ключ) може мати кілька книг, тому використовується multimap.
class Library {
private:
    typedef std::multimap<std::string, Book> Catalog;
    Catalog books;

public:
    // Нове надходження
    void addBook(const Book& b);
    // Списання одного примірника книги; повертає true, якщо книгу знайдено
    bool removeBook(const std::string& author, const std::string& title);

    // Пошук
    std::vector<Book> findByAuthor(const std::string& author) const;
    std::vector<Book> findByYear(int year) const;

    std::size_t countByAuthor(const std::string& author) const;
    std::size_t countByYear(int year) const;
    std::size_t countCopies(const std::string& author, const std::string& title) const;

    std::size_t size() const { return books.size(); }
    bool empty() const { return books.empty(); }

    // Виведення всього каталогу (впорядкований за автором)
    void print(std::ostream& out) const;
};

#endif
