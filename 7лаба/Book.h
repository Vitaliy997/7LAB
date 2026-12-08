#ifndef BOOK_H
#define BOOK_H

#include <iostream>
#include <string>
#include <stdexcept>

// Допоміжна функція: видаляє пробіли на початку й в кінці рядка
std::string trim(const std::string& s);

// Клас КНИГА: прізвище та ініціали автора, назва, рік видання
class Book {
private:
    std::string author;   // прізвище та ініціали автора
    std::string title;    // назва книги
    int         year;     // рік видання

public:
    static const int MIN_YEAR;
    static const int MAX_YEAR;

    Book();
    Book(const std::string& author, const std::string& title, int year);

    const std::string& getAuthor() const { return author; }
    const std::string& getTitle()  const { return title; }
    int                getYear()   const { return year; }

    void setAuthor(const std::string& a);
    void setTitle(const std::string& t);
    void setYear(int y);

    friend bool operator==(const Book& a, const Book& b);
    // Введення одного рядка у форматі "Автор;Назва;Рік"
    friend std::istream& operator>>(std::istream& in, Book& b);
    friend std::ostream& operator<<(std::ostream& out, const Book& b);
};

#endif
