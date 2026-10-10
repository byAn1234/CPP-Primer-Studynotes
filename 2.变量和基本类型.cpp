#include <iostream>
using namespace std;
// 加上关键字 extern 可以声明一个在其他翻译单元定义的变量
extern int a6; // 声明一个 a6（不定义）
extern int a7 = 1; // 带初始化器的 extern 实际上是定义（初始化器使其成为定义）
// 注意：带初始化器的 extern 在任何作用域都是定义；
// 在函数体内写成带初始值的 extern 会成为定义，但通常不推荐这样做以免产生链接或可见性混淆。

int reused = 67;//函数体外的变量拥有全局作用域

int main2() {//main函数具有全局作用域

	//2.1.1☆算数类型☆
	//char字符 wchar_t宽字符  char16_t char32_t Unicode字符
	//这四个类型只是“容器”，它们里面存的是二进制数字（编码）。

	// char 恰好占 1 个字节（sizeof(char)==1），单字节 char 无法表示多字节字符如中文或 Emoji
	// C++ 标准并不指定 char 的字符编码（源文件编码和运行时/实现决定）
	// UTF-8 在许多平台上常见但不是强制的

	// wchar_t 是较早用于表示“宽字符”的类型，目的是能表示比单字节 char 更大的字符集
	// 它的大小与编码由实现决定：Windows 常为 2 字节，许多 Unix-like 系统为 4 字节
	// 可移植性存在问题。对于明确的 Unicode 宽字符，
	// 推荐使用 C++11 的 char16_t/char32_t 或在多数平台使用 UTF-8（char）配合相应库

	// C++11 引入的char16_t和char32_t
	//char16_t	恰好 2 字节	官方标准编码UTF-16
	//char32_t	恰好 4 字节	官方标准编码UTF-32
	
	//整形都分为带符号的 int ，不带符号的 unsigned int
	//char 有三种 char    signed char    unsigned char
	//所以不要在算术表达式中用char和bool
	// 一般选用int，如果超出int就使用long long 
	//浮点运算一般用double精度更高，且计算代价与float差不多
	//一般小数默认也是double类型


	//2.1.2☆类型转换☆

	//当算术表达式中既有int值又有无符号数时
	//int会被转换为无符号数
	//从而出现以下问题：
	unsigned u1 = 10;
	int i2 = -42;
	cout << i2 + i2 << endl;//输出-84
	cout << u1 + i2 << endl;//输出4294967264，u1+u2结果为负，但无符号类型不能存负数
	//也可能出现意想不到的死循环：
	//for(unsigned i=10 ; i>=0 ; --i )
	//处理无符号类型时不要写 >= 0，一律改成 > 0 并配合下标偏移（i - 1）来处理。
	//所以尽量不要混用无符号类型和带符号类型


	//2.1.3☆字面值常量☆
	//字符串字面值实际上是常量字符构成的数组

	// C++ 中常见的转义字符包括：换行 \n、制表 \t、响铃 \a、纵向制表 \v、退格 \b、回车 \r、换页 \f
	// 还有双引号 \"、单引号 \'、反斜杠 \\、问号 \?
	// 通用字符名形式有 \uXXXX 和 \UXXXXXXXX（在源代码中用于表示 Unicode 字符，需编译器和源文件编码支持）
	// 泛化的数值转义有最多 3 位的八进制 \ooo，以及以 \x 开头的十六进制，\x 后可以跟 1 个或多个十六进制数字
	
	//通过加前后缀可以改变字面值的默认类型
	//使用长整型字面值时应该用大写的L标记
	//因为l与1容易搞混
	
	//前缀
	// u char16_t 
	//U char32_t
	//L wchar_t
	//u8 含义是UTF-8  char
	//后缀
	// 整形类型
	//u or U  unsigned
	//l or L long
	//ll or LL  long long
	//浮点型
	//f or F  float
	//l or L  long double

	//nullptr是指针的字面值


	//2.2☆变量☆
	
	//初始化（初始化很重要！）
	//初始化是创建变量时赋予一个初始值
	//初始化不是赋值

	//C++11新加入了列表初始化（花括号）
	// 无论是初始化还是赋值现在都可以用花括号括起来的初始值了
	//有四种初始化的格式：
	int a1 = 0;
	int a2(0);
	int a3 = { 0 };
	int a4{ 0 };
	//列表初始化特点：
	//当使用列表初始化且初始值有丢失风险是，编译器会报错
	//例如：
	double d1 = 3.14;
	// 列表初始化会禁止窄化转换，例如下面会导致编译错误：
	// int a5 = { d1 }; // 会因为从 double 到 int 的窄化而报错

	//如果定义时没有初始化，一般变量会被默认初始化
	//但定义在函数体内部的内置变量类型将不会被初始化！！！
	//未被初始化的内置变量类型的值是未定义的！！！


	//2.2.4☆名字的作用域☆

 int unique = 0;//unique在main函数里，拥有块作用域
	cout << unique << " " << reused << endl;//在下一行重名变量出现前，使用的是全局变量
	int reused = 0;//这里是与第9行重名的局部变量
	cout << unique <<" "<< reused << endl;//使用局部变量

	cout << unique << " " << ::reused << endl;//通过::显示访问全局变量reused


//2.3☆复合类型☆
//引用和指针就是复合类型
//引用是一个变量的别名，指针是一个变量的地址
//引用必须在定义时初始化，且不能改变引用的对象
//指针可以在定义时初始化，也可以在之后赋值，指针可以改变
//引用和指针都可以用来间接访问变量
//引用本身不是对象，所以不能定义引用的引用
//指针是对象，指针本身有地址和大小


//☆空指针☆
//必须初始化所有指针
//推荐使用nullptr表示空指针，(C++11)
int *ptr = nullptr;//nullptr是指针的字面值
int *ptr2 = 0;//0也可以表示空指针，但不推荐使用
int *ptr3 = NULL;//NULL是宏定义，值为0，也可以表示空指针，但不推荐使用
//另外两种的缺陷：
//因为 0 本身是 int 类型，
//在函数重载时，编译器会优先把它当成整数，
//而不是指针,这会导致程序调用错误版本的函数，
//引发难以排查的逻辑Bug。

//任何非0指针，在条件中都是true，空指针在条件中是false
//*void* 是一种特殊的指针类型
//它可以指向任何类型的数据

//指针是对象，所有存在指针的引用
int *ptr4 =nullptr;
int *&pptr = ptr4;//指针的引用，pptr是ptr4的别名


//☆const限定符☆
//const对象必须在定义时初始化
//const对象的值不能被改变
//const对象被设定只在文件内有效
//可以通过extern关键字在其他文件中访问const对象
//例如：
//file1.cpp中有：extern const int bufSize = 1024;
//在file2.cpp中有：extern const int bufSize;（声明）
//既可以在file2中使用同一个bufSize


//☆常量引用☆
//引用可以绑定到const对象上
const int c1 = 42;
const int &r1 = c1;//引用及其对象都应该是常量
//int &r2 = c1;错误，不能将非常量引用绑定到常量对象上

//常量引用允许用任意表达式作为初始值
const int &r3 = 42;//常量引用可以绑定到字面值常量上
const int &r4 = c1 * 2;//常量引用可以绑定到表达式上,这样可以延长临时对象的寿命
//const & 只能延长临时变量（如字面量、表达式结果、类型转换结果）的生命周期，
//不能延长普通局部变量的生命周期。

//int &r5 = c1 * 2;错误，不能将非常量引用绑定到表达式上

double d2 = 3.14;
const int &r6 = static_cast<int>(d2);//用static_cast显式转换，避免C4244警告
//虽然可以这样写，但编译器实际上干了以下事
//double d2 = 3.14;
//int temp = (int)d2;  
//const int &r6 = temp; 
//编译器偷偷生成一个临时 int，值为 3
//常量引用绑定到临时量上
//因此，修改d2的值不会影响r6的值

//指向常量的指针(保护值)
const double pi1 = 3.14;
const double pi2 = 3.14;

//double *ptr5 = &pi;//错误，不能将指向常量的指针赋值给非常量指针
const double *ptr6 = &pi1;//正确，指针本身可以改变，但不能通过指针修改pi的值
ptr6 = &pi2;//正确，指针本身可以改变，但不能通过指针修改pi的值

double dval =3.14;
ptr6 = &dval;//正确，但是不能通过ptr6修改dval的值


//☆const指针☆
//常量指针必须初始化
//常量指针不能改变指向的地址
int errNumb = 0;
int *const curErr = &errNumb;//正确，指针本身不能改变，但可以通过指针修改errNumber的值

//从右往左阅读可以有效的分辨这些声明的含义

//顶层const和底层const
//顶层const是指针本身是常量，不能改变指向的地址
//底层const是指针指向的对象是常量，不能通过指针修改对象的值
//const int *const p3 =p2 //靠右的const是顶层const，靠左的const是底层const
//const int *r =ci//用于声明引用的const都是底层const


//☆常量表达式
//常量表达式是指值不会改变
//且在编译时就能求值的表达式
//constexpr关键字用于声明常量表达式(C++11)（强制检查是不是常量表达式）
constexpr int mf = 20;//mf是常量表达式

//constexpr声明中如果定义了一个指针
//那么constexpr仅对指针有效
const int *p =nullptr;//p是一个指向整形常量的指针
constexpr int *p2 =nullptr;//p2是一个指向整数的常量指针


//☆类型别名☆
//关键字typedef和using都可以用来定义类型别名
//typedef是C语言的关键字，using是C++11引入的关键字
typedef double wages;//wages是double的别名
//typedef wages base, *p;//base是double的别名，p是double*的同义词
using wages2 = double;//wages2是double的别名

typedef char *pstring;//pstring是char*的别名
const pstring cstr = 0;//cstr是一个指向char的常量指针
//绝大多数初学者看到 const pstring cstr
//会下意识地把 pstring 展开替换变成 const char *cstr
//从而认为 cstr 是“指向常量字符的指针”（底层const，内容不能改）。
//实际上pstring是指向char的指针，
//因此const pstring cstr = 0;是“指向 char 的常量指针”（顶层const，指针本身不能改）


//☆auto类型推断☆
//auto关键字用于类型推断
//编译器会根据初始化表达式的类型来推断变量的类型
//auto会忽略顶层const，但不会忽略底层const
const int ci = 0, &cr = ci;
auto b = ci;//b是int类型，顶层const被忽略
auto c = cr;//c是int类型，顶层const被忽略
auto d = &ci;//d是const int*类型，底层const不会被忽略
auto e = &cr;//e是const int*类型，底层const不会被忽略

//如果希望保留顶层const，需要明确指出
const auto f = ci;//f是const int类型，顶层const被保留


//decltype关键字用于类型推断（C++11）
//decltype的作用是选择并返回操作数的类型
//例子：decltype(f()) g = 0;//g的类型与f()的返回类型相同
//decltype处理顶层const和引用的保留规则与auto不同
// 注意：下面的变量名加了后缀（bd/cd/dd/ed/pi），
// 是为了避免与上面 auto 示例里已用过的 b/c/d/e/p 重名
int a = 0;
int i = 42, & r = i, * pi = &i;
decltype(r + 0) bd = 0;//r + 0的类型是int，bd的类型是int
decltype(*pi) cd = a;//*pi的类型是int&，cd的类型是int&

//decltype对括号的处理规则：

decltype((i)) dd = a; // dd的类型是int&
// 因为这里多了一层括号
// 加了括号后，(i) 就不再是一个单纯的“变量名”
// 变成了一个左值表达式
//而decltype 作用于一个左值表达式（且不是单纯的变量名）
// 那么它推导出的类型是 左值引用（T&）

decltype(i) ed = 0; // ed的类型是int



//预处理器指令（#ifndef、#define、#endif）
//这些可以用来防止头文件被重复包含
// 标签名应该是唯一的，通常使用头文件名的大写形式加下划线
// 例：
// 文件名：任意.h
//#ifndef 全大写文件名_H   // 例如：PERSON_H
//#define 全大写文件名_H
// 这里放你的所有代码（类、函数声明、常量、引用其他头文件等）
//#endif // 结束

//#pragma once 也可以用来防止头文件被重复包含



	return 0;
}