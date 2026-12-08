#include "Library.h"
#include <algorithm>

void Library::addBook(const Book& b) {
    books.insert(std::make_pair(b.getAuthor(), b));
}

bool Library::removeBook(const std::string& author, const std::string& title) {
    std::pair<Catalog::iterator, Catalog::iterator> range = books.equal_range(trim(author));
    for (Catalog::iterator it = range.first; it != range.second; ++it) {
        if (it->second.getTitle() == trim(title)) {
            books.erase(it);          // видаляємо лише один примірник
            return true;
        }
    }
    return false;
}

std::vector<Book> Library::findByAuthor(const std::string& author) const {
    std::vector<Book> res;
    std::pair<Catalog::const_iterator, Catalog::const_iterator> range =
        books.equal_range(trim(author));
    for (Catalog::const_iterator it = range.first; it != range.second; ++it)
        res.push_back(it->second);
    return res;
}

std::vector<Book> Library::findByYear(int year) const {
    std::vector<Book> res;
    SameYear pred(year);
    Catalog::const_iterator it = books.begin();
    while ((it = std::find_if(it, books.end(), pred)) != books.end()) {
        res.push_back(it->second);
        ++it;
    }
    return res;
}

std::size_t Library::countByAuthor(const std::string& author) const {
    return books.count(trim(author));
}

std::size_t Library::countByYear(int year) const {
    return static_cast<std::size_t>(std::count_if(books.begin(), books.end(), SameYear(year)));
}

std::size_t Library::countCopies(const std::string& author, const std::string& title) const {
    std::size_t n = 0;
    std::pair<Catalog::const_iterator, Catalog::const_iterator> range =
        books.equal_range(trim(author));
    for (Catalog::const_iterator it = range.first; it != range.second; ++it)
        if (it->second.getTitle() == trim(title)) ++n;
    return n;
}

void Library::print(std::ostream& out) const {
    if (books.empty()) { out << "  Каталог порожній\n"; return; }
    int n = 0;
    for (Catalog::const_iterator it = books.begin(); it != books.end(); ++it)
        out << "  " << ++n << ". " << it->second << "\n";
}
