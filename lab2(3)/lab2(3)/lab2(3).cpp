#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>

const std::string default_filename = "restaurants_data.txt";

class Restaurant {
private:
    std::string name;
    std::string address;
    int yearFounded;
    double rating;
    int visitorsPerMonth;

    std::vector<int> monthlyVisitors;//хранение данных о посетителях по месяцам
    std::vector<double> monthlyRatings;//хранение данных о рейтингах по месяцам

public:

    Restaurant() : yearFounded(0), rating(0.0), visitorsPerMonth(0) {//конструктор
        name = "";
        address = "";
    }

    Restaurant(const std::string& name, const std::string& address, int year, double initialRating, int initialVisitors)
        : name(name), address(address), yearFounded(year), rating(initialRating), visitorsPerMonth(initialVisitors) {//основной конструктор
    }

    ~Restaurant() {//деструктор
    }

    const std::string& getName() const { return name; }
    const std::string& getAddress() const { return address; }
    int getYearFounded() const { return yearFounded; }
    double getCurrentRating() const { return rating; }
    int getVisitorsPerMonth() const { return visitorsPerMonth; }
    void setName(const std::string& n) { name = n; }
    void setAddress(const std::string& a) { address = a; }
    void setYearFounded(int y) { yearFounded = y; }
    void setRating(double r) { rating = r; }
    void setVisitorsPerMonth(int v) { visitorsPerMonth = v; }

    void addMonthlyData(int visitors, double rating) {//добавление новых месячных данных
        monthlyVisitors.push_back(visitors);
        monthlyRatings.push_back(rating);
    }

    int getTotalVisitors() const {//расчет общего числа посетителей за все месяцы
        int sum = 0;
        for (int v : monthlyVisitors) {
            sum += v;
        }
        return sum;
    }

    double getAverageRating() const {//расчет среднего рейтинга за все месяцы
        if (monthlyRatings.empty()) return 0.0;
        double sum = 0.0;
        for (double r : monthlyRatings) {
            sum += r;
        }
        return sum / monthlyRatings.size();
    }

    bool serialize(const std::string& filename) const {//сохранение данных ресторана в файл
        std::ofstream ofs(filename, std::ios::app);//открываем файл, чтобы добавить данные в конец

        if (!ofs.is_open()) return false;

        ofs << name << ";" << address << ";" << yearFounded << ";" << rating << ";" << visitorsPerMonth;//запись основных полей

        for (int v : monthlyVisitors) {
            ofs << ";" << v;//запись посетителей
        }

        for (double r : monthlyRatings) {
            ofs << ";" << r;//запись рейтингов
        }

        ofs << "\n";
        return true;
    }

    bool serialize() const {//сохранение
        return serialize(default_filename);
    }

    bool deserialize(const std::string& filename) {//чтение данных ресторана из файла
        std::ifstream ifs(filename);
        if (!ifs.is_open()) return false;

        monthlyVisitors.clear();
        monthlyRatings.clear();

        std::string line;

        if (std::getline(ifs, line)) {//чтение одной строки
            std::stringstream ss(line);
            std::string segment;

            int dataIndex = 0;
            while (std::getline(ss, segment, ';')) {//парсинг полей по разделителю
                switch (dataIndex) {
                case 0: name = segment; break;
                case 1: address = segment; break;
                case 2: yearFounded = std::stoi(segment); break;
                case 3: rating = std::stod(segment); break;
                case 4: visitorsPerMonth = std::stoi(segment); break;
                default:
                    if (dataIndex >= 5 && dataIndex < 5 + 3) {
                        monthlyVisitors.push_back(std::stoi(segment));
                    }
                    else if (dataIndex >= 5 + 3 && dataIndex < 5 + 3 + 3) {
                        monthlyRatings.push_back(std::stod(segment));
                    }
                    break;
                }
                dataIndex++;
            }
        }
        return true;
    }

    bool deserialize() {//чтение данных из файла
        return deserialize(default_filename);
    }

    void print() const {//вывод информации о ресторане
        std::cout << "\n------------------------------------" << std::endl;
        std::cout << "Название: " << name << std::endl;
        std::cout << "Адрес: " << address << std::endl;
        std::cout << "Год основания: " << yearFounded << std::endl;
        std::cout << "Текущий рейтинг: " << rating << std::endl;
        std::cout << "Посетителей за месяц: " << visitorsPerMonth << std::endl;

        std::cout << "--- Статистика за 3 месяца (Март-Май) ---" << std::endl;
        std::cout << "Общее число посетителей: " << getTotalVisitors() << std::endl;
        std::cout << "Средний рейтинг: " << getAverageRating() << std::endl;
        std::cout << "------------------------------------" << std::endl;
    }
};

int main() {
    setlocale(LC_ALL, "Rus");

    Restaurant* cafe = new Restaurant("Кафе Парус", "ул. Петровского, 10", 2018, 4.5, 12000);
    Restaurant* sushi = new Restaurant("Суши бар", "Ленинский пр., 50", 2020, 4.2, 18000);

    Restaurant pizza;

    pizza.setName("Пиццерия Lux");
    pizza.setAddress("ул.Пинтера, 3");
    pizza.setYearFounded(2015);
    pizza.setRating(4.8);
    pizza.setVisitorsPerMonth(15000);

    cafe->addMonthlyData(12500, 4.6);
    cafe->addMonthlyData(11000, 4.4);
    cafe->addMonthlyData(13000, 4.7);

    sushi->addMonthlyData(18500, 4.1);
    sushi->addMonthlyData(17000, 4.3);
    sushi->addMonthlyData(20000, 4.4);

    pizza.addMonthlyData(16000, 4.9);
    pizza.addMonthlyData(14500, 4.7);
    pizza.addMonthlyData(17500, 4.8);

    std::ofstream ofs(default_filename, std::ios::trunc); ofs.close();//очистка файла перед записью новых данных

    cafe->serialize("cafe_data.txt");//сохранение кафе в отдельный файл
    sushi->serialize();//сохранение суши бара
    pizza.serialize();//сохранение пиццерии

    std::vector<Restaurant> sortableRestaurants = { *cafe, *sushi, pizza };//копирование объектов в вектор для сортировки

    std::cout << "\nРейтинговый список(по убыванию общего числа посетителей за 3 месяца)" << std::endl;

    std::sort(sortableRestaurants.begin(), sortableRestaurants.end(),//сортировка
        [](const Restaurant& a, const Restaurant& b) {
            return a.getTotalVisitors() > b.getTotalVisitors();//для сравнения
        });

    for (int i = 0; i < sortableRestaurants.size(); ++i) {
        const auto& r = sortableRestaurants[i];
        std::cout << i + 1 << ". " << r.getName()
            << " | Адрес: " << r.getAddress()
            << " | Основан: " << r.getYearFounded()
            << " | Текущий Рейтинг: " << r.getCurrentRating()
            << " | Общее число посетителей (3 мес.): " << r.getTotalVisitors() << std::endl;
    }

    std::cout << "\nРейтинговый список(по убыванию среднего рейтинга за 3 месяца)" << std::endl;

    std::sort(sortableRestaurants.begin(), sortableRestaurants.end(),//сортировка
        [](const Restaurant& a, const Restaurant& b) {
            return a.getAverageRating() > b.getAverageRating();//для сравнения
        });

    for (int i = 0; i < sortableRestaurants.size(); ++i) {
        const auto& r = sortableRestaurants[i];
        std::cout << i + 1 << ". " << r.getName()
            << " | Адрес: " << r.getAddress()
            << " | Основан: " << r.getYearFounded()
            << " | Текущий Рейтинг: " << r.getCurrentRating()
            << " | Средний Рейтинг (3 мес.): " << r.getAverageRating() << std::endl;
    }

    delete cafe;//освобождение памяти
    delete sushi;

    return 0;
}