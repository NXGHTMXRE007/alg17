#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Абстрактный базовый класс
class MediaItem {
protected:
    string title;
    int year;
    string genre;

public:
    MediaItem(const string& t, int y, const string& g)
        : title(t), year(y), genre(g) {}

    // Виртуальный деструктор 
    virtual ~MediaItem() {}

    // Чисто виртуальный метод
    virtual void use() const = 0;

    // Виртуальный метод вывода информации
    virtual void printInfo() const {
        cout << "[" << title << "] (" << year << "), жанр: " << genre;
    }
};

// Производный класс 1: Книга
class Book : public MediaItem {
private:
    int pages;

public:
    Book(const string& t, int y, const string& g, int p)
        : MediaItem(t, y, g), pages(p) {}

    // Специфичный метод книги
    void read() const {
        cout << "Читаем книгу \"" << title << "\" (" << pages << " стр.)\n";
    }

    // Переопределение чисто виртуального метода для полиморфного вызова
    void use() const override {
        read();
    }
};

// Производный класс 2: DVD
class DVD : public MediaItem {
private:
    int durationMin;

public:
    DVD(const string& t, int y, const string& g, int dur)
        : MediaItem(t, y, g), durationMin(dur) {}

    // Специфичный метод DVD
    void watch() const {
        cout << "Смотрим DVD \"" << title << "\" (" << durationMin << " мин.)\n";
    }

    void use() const override {
        watch();
    }
};

// Производный класс 3: Журнал
class Magazine : public MediaItem {
private:
    int issueNumber;

public:
    Magazine(const string& t, int y, const string& g, int issue)
        : MediaItem(t, y, g), issueNumber(issue) {}

    // Специфичный метод журнала
    void browse() const {
        cout << "Листаем журнал \"" << title << "\", выпуск №" << issueNumber << "\n";
    }

    void use() const override {
        browse();
    }
};

void demonstrateItem(const MediaItem* item) {
    item->printInfo();
    cout << " -> ";
    item->use();
}

int main() {
    setlocale(LC_ALL, "ru");

    Book book("Мастер и Маргарита", 1967, "Роман", 480);
    DVD dvd("Начало", 2010, "Фантастика", 148);
    Magazine mag("Мир фантастики", 2024, "Научпоп", 245);

    vector<MediaItem*> library = { &book, &dvd, &mag };

    cout << "Полиморфный вызов через базовый класс\n";
    for (const MediaItem* item : library) {
        demonstrateItem(item);
    }

    cout << "\nПрямой вызов специфичных методов\n";
    book.read();
    dvd.watch();
    mag.browse();

    return 0;
}