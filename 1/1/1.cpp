#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <memory>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <limits>
#include <clocale>

using namespace std;

// Базовый абстрактный класс с виртуальным деструктором
class Device {
protected:
    string brand, model;
    double price;
    int perf;
public:
    Device(string b = "", string m = "", double p = 0, int prf = 1)
        : brand(move(b)), model(move(m)), price(p), perf(prf) {
        if (p < 0 || prf <= 0) throw out_of_range("Некорректные числовые поля");
    }
    virtual ~Device() = default;

    string getBrand() const { return brand; }
    double getPrice() const { return price; }
    int getPerf() const { return perf; }

    virtual void print() const = 0;
    virtual void save(ostream& out) const = 0;
    virtual void load(istream& in) = 0;
};

// Производные классы (Вариант 9: Ноутбук, Смартфон, Планшет)
class Laptop : public Device {
    int bat;
public:
    using Device::Device;
    Laptop(string b, string m, double p, int prf, int bh)
        : Device(move(b), move(m), p, prf), bat(bh) {
        if (bh <= 0) throw out_of_range("Батарея должна быть > 0");
    }
    void print() const override {
        cout << "[Ноутбук] " << brand << " " << model << " | цена: " << price
            << " | произв.: " << perf << " | батарея: " << bat << "ч\n";
    }
    void save(ostream& out) const override {
        out << "LAPTOP|" << brand << "|" << model << "|" << price << "|" << perf << "|" << bat << "\n";
    }
    void load(istream& in) override {
        string p, pr, b;
        if (!getline(in, brand, '|') || !getline(in, model, '|') ||
            !getline(in, p, '|') || !getline(in, pr, '|') || !getline(in, b))
            throw runtime_error("Ошибка формата Laptop");
        *this = Laptop(brand, model, stod(p), stoi(pr), stoi(b));
    }
};

class Smartphone : public Device {
    int cam;
public:
    Smartphone() = default;
    Smartphone(string b, string m, double p, int prf, int mp)
        : Device(move(b), move(m), p, prf), cam(mp) {
        if (mp <= 0) throw out_of_range("Камера должна быть > 0");
    }
    void print() const override {
        cout << "[Смартфон] " << brand << " " << model << " | цена: " << price
            << " | произв.: " << perf << " | камера: " << cam << "Мп\n";
    }
    void save(ostream& out) const override {
        out << "PHONE|" << brand << "|" << model << "|" << price << "|" << perf << "|" << cam << "\n";
    }
    void load(istream& in) override {
        string p, pr, c;
        if (!getline(in, brand, '|') || !getline(in, model, '|') ||
            !getline(in, p, '|') || !getline(in, pr, '|') || !getline(in, c))
            throw runtime_error("Ошибка формата Smartphone");
        *this = Smartphone(brand, model, stod(p), stoi(pr), stoi(c));
    }
};

class Tablet : public Device {
    double diag;
public:
    Tablet() = default;
    Tablet(string b, string m, double p, int prf, double inch)
        : Device(move(b), move(m), p, prf), diag(inch) {
        if (inch <= 0) throw out_of_range("Диагональ должна быть > 0");
    }
    void print() const override {
        cout << "[Планшет] " << brand << " " << model << " | цена: " << price
            << " | произв.: " << perf << " | экран: " << diag << "\"\n";
    }
    void save(ostream& out) const override {
        out << "TABLET|" << brand << "|" << model << "|" << price << "|" << perf << "|" << diag << "\n";
    }
    void load(istream& in) override {
        string p, pr, d;
        if (!getline(in, brand, '|') || !getline(in, model, '|') ||
            !getline(in, p, '|') || !getline(in, pr, '|') || !getline(in, d))
            throw runtime_error("Ошибка формата Tablet");
        *this = Tablet(brand, model, stod(p), stoi(pr), stod(d));
    }
};

template <typename T>
T inputNum(const string& msg, T minV) {
    T x;
    cout << msg;
    if (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("Ожидалось число");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (x < minV) throw out_of_range("Значение меньше минимума");
    return x;
}

string inputLine(const string& msg) {
    string s;
    cout << msg;
    getline(cin, s);
    if (s.empty()) throw invalid_argument("Строка не должна быть пустой");
    return s;
}

int main() {
    setlocale(LC_ALL, "");
    vector<unique_ptr<Device>> items;
    const string file = "devices.txt";

    while (true) {
        cout << "\n1.+Ноутбук 2.+Смартфон 3.+Планшет 4.Список 5.Удалить\n"
            << "6.Сорт.цена 7.Сорт.произв. 8.Поиск бренд 9.Поиск цена<= 10.Сохр 11.Загр 0.Выход\n";
        try {
            int cmd = inputNum<int>("Выбор: ", 0);
            if (cmd == 0) break;

            if (cmd >= 1 && cmd <= 3) {
                string b = inputLine("Бренд: "), m = inputLine("Модель: ");
                double p = inputNum<double>("Цена: ", 0.0);
                int prf = inputNum<int>("Производительность: ", 1);
                if (cmd == 1) items.push_back(make_unique<Laptop>(b, m, p, prf, inputNum<int>("Батарея (ч): ", 1)));
                if (cmd == 2) items.push_back(make_unique<Smartphone>(b, m, p, prf, inputNum<int>("Камера (Мп): ", 1)));
                if (cmd == 3) items.push_back(make_unique<Tablet>(b, m, p, prf, inputNum<double>("Диагональ: ", 0.1)));
            }
            else if (cmd == 4) {
                if (items.empty()) throw logic_error("Каталог пуст");
                for (size_t i = 0; i < items.size(); ++i) { cout << i << ") "; items[i]->print(); }
            }
            else if (cmd == 5) {
                if (items.empty()) throw logic_error("Каталог пуст");
                size_t idx = inputNum<size_t>("Индекс: ", 0);
                if (idx >= items.size()) throw out_of_range("Индекс вне диапазона");
                items.erase(items.begin() + static_cast<ptrdiff_t>(idx));
            }
            else if (cmd == 6) {
                if (items.empty()) throw logic_error("Каталог пуст");
                sort(items.begin(), items.end(), [](const auto& a, const auto& b) { return a->getPrice() < b->getPrice(); });
            }
            else if (cmd == 7) {
                if (items.empty()) throw logic_error("Каталог пуст");
                sort(items.begin(), items.end(), [](const auto& a, const auto& b) { return a->getPerf() > b->getPerf(); });
            }
            else if (cmd == 8) {
                if (items.empty()) throw logic_error("Каталог пуст");
                string b = inputLine("Бренд: ");
                for (const auto& d : items) if (d->getBrand() == b) d->print();
            }
            else if (cmd == 9) {
                if (items.empty()) throw logic_error("Каталог пуст");
                double maxP = inputNum<double>("Макс. цена: ", 0.0);
                for (const auto& d : items) if (d->getPrice() <= maxP) d->print();
            }
            else if (cmd == 10) {
                ofstream out(file);
                if (!out) throw runtime_error("Ошибка открытия файла на запись");
                out << items.size() << "\n";
                for (const auto& d : items) d->save(out);
            }
            else if (cmd == 11) {
                ifstream in(file);
                if (!in) throw runtime_error("Ошибка открытия файла на чтение");
                size_t n;
                if (!(in >> n)) throw runtime_error("Некорректный файл");
                in.ignore(numeric_limits<streamsize>::max(), '\n');
                vector<unique_ptr<Device>> tmp;
                string line, t;
                for (size_t i = 0; i < n; ++i) {
                    if (!getline(in, line)) throw runtime_error("Конец файла");
                    stringstream ss(line);
                    getline(ss, t, '|');
                    unique_ptr<Device> d;
                    if (t == "LAPTOP") d = make_unique<Laptop>();
                    else if (t == "PHONE") d = make_unique<Smartphone>();
                    else if (t == "TABLET") d = make_unique<Tablet>();
                    else throw runtime_error("Неизвестный тип");
                    d->load(ss);
                    tmp.push_back(move(d));
                }
                items = move(tmp);
            }
            else {
                cout << "Неверный пункт\n";
            }
        }
        catch (const exception& e) {
            cout << "Ошибка: " << e.what() << "\n";
        }
    }
    return 0;
}