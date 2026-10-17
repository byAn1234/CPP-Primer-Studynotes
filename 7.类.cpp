#include <iostream>
#include <string>
using namespace std;

//定义在类内的函数是隐式的内联函数
//class和struct的区别：class默认访问权限是private，struct默认访问权限是public

class Person7
{

	//友元函数可以访问类的私有成员
	//友元出现的位置不限，但一般来说，在类的定义中，友元函数的声明通常放在类的开头或结尾，以便于阅读和理解。
	//关键词 friend
	//也可以把其他类定义成友元类，也可以把其他类的成员函数定义成友元函数
	//但是友元不具备传递性，如果类A是类B的友元，类B是类C的友元，那么类A并不是类C的友元。
	//友元的作用是影响访问权限，不是普通意义上的声明
	friend std::istream& read(std::istream& is, Person7& person);
	friend std::ostream& print(std::ostream& os, const Person7& person);

private:
	std::string name;
	std::string address;
	//mutable关键字允许在const成员函数中修改该成员变量的值
	mutable size_t access_count = 0;
public:
	//参数列表后加 const：this 的类型变成了 const ClassName*（指向常量对象的指针）
	//常量成员函数
	auto get_name() const -> std::string const& 
	{ 
		access_count++;  // 允许修改 mutable 成员变量
		return name;
	}

	//在类内定义的函数是隐式的内联函数
	//也可以显示地使用 inline 关键字来声明内联函数
	auto get_addr() const -> std::string const& 
	{ 
		return address; 
	 }

	//C++11中如果要默认的行为，可以在参数列表之后写上 = default
	//来要求编译器生成构造函数
	//如果定义了其他构造函数，编译器就不会生成默认构造函数了
	Person7() = default;
	//{}是构造函数初始列表
	//如果成员是const类型或者引用类型或没提供默认构造函数的类类型
	//则必须在构造函数的初始列表中进行初始化
	//初始化的顺序是按照成员在类中定义的顺序，而不是在构造函数初始列表中出现的顺序
	Person7(const std::string & sname, const std::string & saddr) :name(sname), address(saddr) {}

	explicit Person7(std::istream& is);
};
//在类外定义构造函数
 Person7::Person7(istream& is)
{
	 //this 的真实类型：Person7* const
	 read(is, *this);
}

std::istream& read(std::istream& is, Person7& person)
{
	return is >> person.name >> person.address;
}

std::ostream& print(std::ostream& os, const Person7& person)
{
	return os << person.name << " " << person.address;
}



class Screen
{
private:
	//可以在类内定义类型别名，使用using关键字
	using pos = std::string::size_type;
	string contents;
	pos height = 0, width = 0;
	pos cursor = 0;

public:
	Screen() = default;
	Screen(pos ht, pos wd) :height(ht), width(wd), contents(ht* wd, ' ') {}
	Screen(pos ht, pos wd, char c) :height(ht), width(wd), contents(ht* wd, c) {}

	char get() const { return contents[cursor]; }
	char get(pos r, pos c) const { return contents[r * width + c]; }

	//成员函数返回对象本身的引用，允许连续调用成员函数
	//如果返回的是Screen，则返回的是一个临时对象，不能连续调用成员函数
	Screen& move(pos r, pos c) { cursor = r * width + c; return *this; }
	Screen& set(char c) { contents[cursor] = c; return *this; }
	//基于const的重载
	Screen& display(ostream& os) { do_display(os); return *this; }
	const Screen& display(ostream& os) const { do_display(os); return *this; }

private:
	void do_display(ostream& os) const { os << contents; }
};


//编译器处理完类中的全部声明后，才会处理成员函数的定义
//所以这里的balance()函数会先查找到类外的using Money = double;
//但balance函数会返回名为bal的成员变量，而不是类外的全局变量bal
using Money = double;
string bal;
class Account7
{
public:
	Money balance() const { return bal; }
private:
	using Money = double;//重复定义似乎是有错的，但编译器不负责，《C++Primer》第5版P255
	Money bal;
};

//委托构造函数
class Sales_data
{
	friend bool compareIsbn(const Sales_data& lhs, const Sales_data& rhs);
	friend size_t hasher(const Sales_data& s);
	friend bool eqOp(const Sales_data& lhs, const Sales_data& rhs);
	friend void read(std::istream& is, Sales_data& item);
	friend ostream &operator<<(ostream &os, const Sales_data &item);
	friend istream &operator>>(istream &is, Sales_data &item);
private:
	int isbn = 0;
	std::string bookNo;
	unsigned units_sold = 0;
	double revenue = 0.0;
public:

	Sales_data& combine(const Sales_data& rhs);

	//非委托构造函数
	Sales_data(const std::string& s, unsigned n, double p) :bookNo(s), units_sold(n), revenue(p* n)
	{
		cout << "调用了第一个非委托构造函数" << endl;
	}

	//委托构造函数
	Sales_data() :Sales_data("", 0, 0) { cout << "调用了默认构造函数" << endl; }
	Sales_data(const std::string& s) :Sales_data(s, 0, 0) {}
	//explicit禁止隐式转换
	explicit Sales_data(std::istream& is) :Sales_data() { read(is, *this); cout << "调用了第三个构造函数" << endl; }

};
void read(std::istream& is, Sales_data& item)
{
	double price = 0;
	is >> item.bookNo >> item.units_sold >> price;
	item.revenue = item.units_sold * price;
}

Sales_data& Sales_data::combine(const Sales_data& rhs)
{
	units_sold += rhs.units_sold;
	revenue += rhs.revenue;
	return *this;
}

//聚合类
//聚合类是指没有用户定义的构造函数
//没有私有或受保护的非静态数据成员
//没有虚函数和没有基类的类

//字面值常量类
//成员函数都是字面值类型的聚合类是字面值常量类
//或者满足以下要求的类也是字面值常量类
//1.数据成员都是字面值类型
//2.类至少含有一个 constexpr 构造函数
//3.如果一个数据成员含有类内初始值，初始值必须是常量表达式
// 或者如果成员属于某种类类型，则初始值必须用成员自己的 constexpr 构造函数初始化
//4.类必须使用析构函数的默认定义


//类的静态成员
//静态成员属于类，而不属于类的某个对象
//静态成员在类的所有对象中共享
//声明静态成员加static
//static关键字只出现在类内部的声明语句中
//必须在类外定义静态成员，除非它是一个常量表达式的静态成员
//静态成员存在于程序的整个生命周期中
//类内只能初始化整型类型的静态常量



int main7()
{
	Screen myScreen(5, 5, 'X');
	myScreen.move(4, 0).set('#').display(std::cout);
	std::cout << "\n";
	myScreen.display(cout);
	std::cout << "\n";

	//构造函数的调用顺序：先调用被委托的构造函数，再调用委托构造函数
	Sales_data item1;
	Sales_data item2(cin);


	//隐式的类类型转换
	//只有一个参数的构造函数可以被用作隐式类型转换
	//执行拷贝形式的初始化时
	Sales_data item3;
	string null_book = "9-999-99999-9";
	item3.combine(null_book); //null_book隐式转换为Sales_data对象
	//const Sales_data& rhs可以绑定到临时对象上


	//但转换只能发生一次
	//item3.combine("9-999-99999-9"); 
	//错误，"9-999-99999-9"是const char*类型，会被隐式转换为string类型，然后再转换为Sales_data对象
	//不能直接转换为Sales_data对象


	//如果想要禁止隐式转换，可以使用explicit关键字
	//例：explicit Sales_data(const std::string& s) :Sales_data(s, 0, 0) {}
	//这样就禁止了隐式转换，必须显式调用构造函数
	//item3.combine(cin);//错误
	//explicit关键字只能在类内构造函数声明时使用
	//如果在类外定义构造函数时使用explicit关键字，会报错

	//进行拷贝形式的初始化时，
	//只能使用直接初始化，而不能用explicit构造函数

	//explicit的构造函数可以显示的强制类型转换
	item3.combine(Sales_data("9-999-99999-9")); //显示的强制类型转换为Sales_data对象
	item3.combine(static_cast<Sales_data>(cin)); //显示的强制类型转换为Sales_data对象


	return 0;

}