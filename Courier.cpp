#include "Courier.h"
#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

//Конструктор по умолчанию
courier::courier()
	:age(0), hascriminalrecord(false), status(courierstatus::active),
	averagerating(0.0), orderscount(0) {
	registration = "не зареган";


//Основной конструктор
	courier::courier(const string & name, const string & phonenum, int years,
		const string & town, Vehicletype transport, bool criminal)
		: fullname(name), phone(phonenum), age(years), city(town), vehicle(transport),
		hascriminalrecord(criminal), status(courierstatus::active),
		averagerating(0.0), orderscount(0) {
		registrationdate = "2026-01"; //имитации даты
	}
courier:~courier() {
	//unique_ptr автоматически освободит память
}

//Внутренний метод
bool courier : isvalidphone(const string& ph)const {
	if (ph.length() < 9 || ph.length() > 15) return false;
	for (char c : ph) {
		if (!isdigit(c) && c != '+' && c != '-' && c != ' ') return false;
	} return true;
}

//Сетерры
bool courier::setfullname(const string& name) {
	if (name.length() < 5 || name.length() > 60) {
		cout << "Ошибка: ФИО от 5 до 60 символов\n";
		return false;
	}
	fullName = name;
	return true;
}
bool courier::setphone(const string& ph) {
	if (!isValidPhone(ph)) {
		cout << "Ошибка: некорректный телефон\n";
		return false;
	}
	phone = ph;
	return true;
}
void courier::setage(int years) {
	if (years >= 18 && years <= 65) {
		age = years;
	}
	else {
		cout << "Возраст от 18 до 65\n";
		age = 0;
	}
}
void Courier::setcity(const string& town) {
	city = town;
}
void Courier::setvehicle(Vehicle v) {
	vehicle = v;
}
void Courier::setHasCriminalRecord(bool has) {
	hasCriminalRecord = has;
}

//Гетеры
string courier::getfullname() const { return fullName; }
string courier::getphone() const { return phone; }
string courier::getcity() const { return city; }
Vehicle courier::getvehicle() const { return vehicle; }
int courier::getfge() const { return age; }
bool courier::hascriminal() const { return hascriminalrecord; }
courierstatus courier::getstatus() const { return status; }
double courier::getaveragerating() const { return averageRating; }
string courier::getregdate() const { return registrationDate; }


//Вывод информации
cout << "\n-------------------------\n";
cout << "|          Курьер          |\n";
cout << "|--------------------------|\n";
cout << "|ФИО                       : " << left << setw(22) << fullname    << "|\n";
cout << "|Телефон                       : " << left << setw(22) << phone   << "|\n";
cout << "|Возраст                       : " << left << setw(22) << age     << "|\n";
cout << "|Город                       : " << left << setw(22) << city      << "|\n";
string vehstr;
switch (vehicle) {
case Vehicletype::car:vehstr = "Авто"; break;
case Vehicletype::bike:vehstr = "Велосипед"; break;
case Vehicletype::electrobike:vehstr = "Электровелосипед"; break;
case Vehicletype::foot:vehstr = "Пешком"; break;
}
cout<<"|Транспорт                      : " << left << setw(22) << vehstr  << "|\n";
cout << "|Судимость                       : " << (hascriminalrecord ? "Есть" : "нет") << setw(18) << "|\n";
string statstr = (status == courierstatus::active) ? "Активен" : "Уволен";
cout << "|Статус                       : " << left << setw(22) << statstr << "|\n";
cout << "|Рейтинг                       : " << left << setw(22) << fixed << setprecision(1) << averagerating << "|\n";
cout << "|Дата регистрации               : " << left << setw(22) << registration << "|\n";
cout << "|------------------------------|\n\n";
}

//Регистрация с консоли
void courier::registerfromconsole() {
	cout << "\n= Регистрация курьера =\n\n";

	string input;
	cout << "ФИО: ";
	getline(cin, fullname);

	do {
		cout << "Телефон (+7 или 8...): ";
		getline(cin, input);
	} while (!setphone(input));

	do {
		cout << "Возраст: ";
		cin >> age;
		cin.ignore();
		setage(age);
	} while (age == 0);

	cout << "Город: ";
	getline(cin, city);

	int vehChoice;
	cout << "Транспорт (1-Авто, 2-Велосипед, 3-Скутер, 4-Пешком): ";
	cin >> vehChoice;
	cin.ignore();
	switch (vehChoice) {
	case 1: vehicle = Vehicletype::car; break;
	case 2: vehicle = Vehicletype::bike; break;
	case 3: vehicle = Vehicletype::electrobike; break;
	case 4: vehicle = Vehicletype::foot; break;
	default: vehicle = Vehicletype::foot;
	}
	char ans;
	cout << "Есть судимость? (y/n): ";
	cin >> ans;
	cin.ignore();
	hascriminalrecord = (ans == 'y' || ans == 'Y');

	status = courierstatus::active;
	registrationdate = "2026-01";

	cout << "\nКурьер зарегистрирован!\n";
}

// Принять заказ
void courier::acceptorder(const string& addr, const string& desc) {
	if (status != courierstatus::active) {
		cout << "Курьер уволен, не может принимать заказы!\n";
		return;
	}
	auto newOrder = make_unique<order>();
	newOrder->adres = addr;
	newOrder->description = desc;
	orders.push_back(move(newOrder));
	cout << "Заказ принят!\n";
}

// Завершить заказ
void courier::completeorder(size_t index, double orderrating) {
	if (index >= orders.size() || orders[index]->completed) {
		cout << "Неверный индекс или заказ уже завершён!\n";
		return;
	}
	if (orderrating < 1.0 || orderrating > 5.0) {
		cout << "Рейтинг должен быть от 1 до 5!\n";
		return;
	}
	orders[index]->completed = true;
	orders[index]->rating = orderrating;
	completeorder++;
	updateaveragerating();
	checkfired();
	cout << "Заказ завершён!\n";
}

// Обновить средний рейтинг
void courier::updateaveragerating() {
	if (orderscount == 0) return;
	double sum = 0.0;
	for (const auto& ord : orders) {
		if (ord->completed) sum += ord->rating;
	}
	averagerating = sum / orderscount;
}

// Проверка на увольнение
void courier::checkfired() {
	if (averagerating < 3.0 && orderscount >= 3) {
		// после 3 заказов, если <3.0
		status = courierstatus::fired;
		cout << "Рейтинг слишком низкий! Курьер уволен.\n";
	}
}

// Вывод списка заказов
void courier::printorders() const {
	cout << "\nСписок заказов для " << fullname << ":\n";
	for (size_t i = 0; i < orders.size(); ++i) {
		cout << i << ": Адрес: " << orders[i]->adres
			<< ", Описание: " << orders[i]->description
			<< ", Статус: " << (orders[i]->completed ? "Завершён" : "В работе")
			<< ", Рейтинг: " << orders[i]->rating << "\n";
	}
	cout << "\n";
}