#pragma one
#ifndef COURIER_H
#define COURIER_H

#include <string>
#include <memory>  // для unique_ptr
#include <vector>

using namespace std;

enum class courierstatus { active, fired}; //статус курьера

enum class Vehicletype { car, bike, electrobike, foot};//транспорт

struct order { //заказ
	string adres;
	string description;
	bool completed = false;
	double rating = 0.0; // рейтинг (от 1 до 5)
};

//базовый класс
class courier {
private://закрытые поля - только внутри класса
	string fullname;
	string phone;
	string city;
	Vehicletype vehicle;
	int age;
	bool hascriminalrecord;
	courierstatus status;
	double averagerating;//средний рейтинг
	int orderscount;//счетчик завершенных закзаов

	vector<unique_ptr<order>> orders;

	//Проверка телефона
	bool isvalidphone(const string& ph) const;

	//модификатор доступа защищенный (дает доступ внутри класса родителя и наследника)
	//но все еще не дает доступ в основном потоке программы
protected:
	//Защищенное поле
	string registration;
public:
	//Конструктор по умолчанию
	courier();

	//Основной констурктор
	courier(const string& name, const string& phonenum, int years,
		const string& town, Vehicletype transport, bool criminal);
	//Деструктор 
	~courier();
	
	//Проверочные сеттеры
	bool setfullname(const string& name);
	bool setphone(const string& ph); 
	void setage(int years);
	void setcity(const string& town);
	void setvehicle(Vehicletype v);
	void setcriminalrecord(bool has);

	//Гетторы
	string getfullname() const;
	string getphone() const;
	string getcity() const;
	Vehicletype getvehicle() const;
	int getage() const;
	bool hascriminal() const;
	courierstatus getstatus() const;
	string getregdate() const;
	
	//Метод вывода информации
	void printinfo() const;

	//Метод регистрации с консоли
	void registerfromconsole();

	//Методы для работы
	void acceptorder(const string& addr, const string& desc);
	void completeorder(size_t index, double orderrating);
	void updateaveragerating();
	void checkfired(); //проверка на увольнение (если рейтинг от < 3)
	void printorders() const;
};
#endif  // COURIER_H