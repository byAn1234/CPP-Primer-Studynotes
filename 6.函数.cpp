#include<iostream>
#include<initializer_list>
using namespace std;

//名字有作用域，对象有生命周期
//普通的局部变量会在程序达到其定义所在的块末尾时被销毁
//可以将局部变量定义成static类型，局部静态对象直到程序终止才被销毁
//函数和变量都建议在头文件中声明，源文件中定义

//如果形参是引用类型，他将绑定在对应的实参上
//否则，会将实参的值拷贝后赋给形参
//函数使用引用形参可以避免拷贝
//当实参的值是右值时，形参不能为引用类型

//void fcn(const int i){}这里是顶层const
// 顶层 const 在函数声明中不会影响函数的“类型”，所以会被编译器无视。
void fcn(const int i) {}
//void fcn(int i) {}  错误！重定义，与上一行冲突


//除非有明确的目的是为了改变这个引用变量
//否则应该尽量使用常量引用


void print(const int*) {};
//void print(const int[]) {};
//void print(const int[10]) {};
//这三个print函数实际上是等价的

//void print(const int ia[10]){
//	for (size_t i = 0; i != 10; ++i)
//		cout << ia[i] << endl;
//}
//当数组作为实参的时候，会被自动转换为指向首元素的指针。
// 因此函数形参接受的是一个指针。
// 如果要让这个代码成功运行，可以将实参改为数组的引用。
void print(const int(&ia)[10])
{
	for (size_t i = 0; i != 10; ++i)
		cout << ia[i] << endl;
}


//处理不同数量实参的函数

//可以传递名为initializer_list的类型（所有实参的类型相同）
//initializer_list对象中的元素永远是常量值
void error_msg(initializer_list<string> i1)
{
	for(const auto &a : i1)
	{
		cout << a << " ";
	}
}

//省略符形参   ...
//便于C++访问特殊的C代码而设置的
void foo(...) {}

//函数指针
bool lengthCompare(const string& s1, const string& s2)
{ 
	cout << s1 << " " << s2<<" ";
	return true;
}

//第三个形参看起来是函数声明实际上是当成函数指针使用
void useBigger(const string& s1, const string& s2, bool pf(const string&, const string&));
void useBigger(const string& s1, const string& s2, bool (*pf)(const string&, const string&));//与上面等价的声明

//可以用函数别名和decltype简化声明
//Func 和Func2是函数类型
typedef bool Func(const string&, const string&);
typedef decltype(lengthCompare) Func2;//等价的类型
//FuncP和FuncP2是指向函数的指针
typedef bool(*FuncP)(const string&, const string&);
typedef decltype(lengthCompare) *FuncP2;//等价的类型
//decltype作用于函数时，与数组情况相似，返回的是函数类型，而非指针类型，故要加上*

//useBigger的等价声明
void useBigger(const string& s1, const string& s2, Func);
//Func（函数类型）会被编译器自动当成 FuncP（函数指针类型）来使用
// 所以，写 Func 和写 FuncP 在参数列表里，最终编译器的结果完全一样
void useBigger(const string& s1, const string& s2, FuncP2);


//返回指向函数的指针
using F = int(int*, int);//F是函数类型不是指针
using PF = int(*)(int*, int);//PF是指针

PF f1(int);//正确，PF是指向函数的指针，f1返回指向函数的指针
//F f1(int); //错误，F是函数类型，f1不能返回一个函数
F* f1(int);//正确

//也可以用以下形式声明f1
int (*f1(int))(int*, int);

auto f1(int) -> int (*)(int*, int);


int main6()
{
	//initiallizer_list可以传入不同数量的实参
	error_msg({ "Hello" });
	error_msg({ "Hello","World"});
	cout << endl;

	//函数指针
	bool (*pf)(const string&s1, const string&s2);

	pf = lengthCompare;//pf是指向一个函数的指针
	pf = &lengthCompare;//取址符号是可选的
	//以下三个调用是等价的
	bool p1 = pf("1", "2");
	bool p2 = (*pf)("3", "4");
	bool p3 =lengthCompare("5", "6");
	cout << endl;

	return 0;
}


//return
//不要返回局部对象的引用或指针
//函数的返回也可以是左值
//C++11规定了函数还可以返回花括号包围的值的列表


//声明一个返回数组指针的函数
//int (*func(int i))[10];//括号是必须的，否则就变成了返回一个装着指针的数组

//C++11中有尾置返回类型来简化上述声明
//在本应该出现返回类型的地方放一个auto
//然后在形参列表后加上->和真正的返回类型
//auto func2() -> int (*)[];

//如果知道函数返回的指针将指向哪个数组，也可以用decltype声明返回类型
int odd[] = { 1,3,5 };
int even[] = { 2,4,6 };
decltype(odd) * arrptr(int i)//decltype不负责把odd转换成指针，所以要补上*
{
	return (i % 2) ? &odd : &even;
}


//函数重载
//const_cast和重载
const string& shorterString(const string& s1, const string& s2) 
{
	return s1.size() <= s2.size() ? s1 : s2;
}
string& shorterString(string& s1, string& s2)
{
	// 1. 使用 const_cast 为 s1 和 s2 添加 const，以调用 const 版本
	auto& r = shorterString(const_cast<const string&>(s1),const_cast<const string&>(s2));
	// 2. 使用 const_cast 移除返回值 r 的 const 属性
	return const_cast<string&>(r);
}


//在局部作用域里声明函数不是一个好习惯
//一旦某个形参被赋予了默认值，那么它之后的形参都必须要有默认值
//通常应该在函数声明中指定默认形参，然后将声明放进合适的头文件中
//尽量让不常用的默认值形参出现在前面
//局部变量不能作为默认实参初始值


//内联函数
//内联函数可以避免函数调用的开销
// 一般内联函数用于优化规模小，流程直接，调用频繁的函数
//加上关键字inline就可以变成内联函数
//例：
//inline const string& shorterString(const string& s1, const string& s2)
//{
//	return s1.size() <= s2.size() ? s1 : s2;
//}
//内联函数和constexpr函数可以多次定义
//但多次定义必须完全一致
//所以内联函数和constexpr函数通常定义在头文件中


//调试帮助
//assert预处理宏（定义在cassert头文件里）
//assert(expr);先对expr求值，若为假，assert输出信息并终止程序
//若为真，assert什么也不做
//NDEBUG预处理变量
//如果 NDEBUG 被定义（#define NDEBUG 或编译器设置）
//编译器会把代码中所有的 assert 宏替换成空语句（((void)0)）
//也就是直接删除，完全不编译进程序。



