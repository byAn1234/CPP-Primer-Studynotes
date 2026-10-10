#include<iostream>
using namespace std;
int main4()
{
	system("chcp 65001");

	int a1 = 0, a2 = 1;
	int* p1 = &a1;
	int* p2 = &a2;
	decltype(*p1) b1 = a2;//decltype作用于左值，得到的是一个引用类型
	decltype(&p1) b2 = &p2;//取址运算生成右值，所以decltype结果是int**

	//复合表达式中，括号里的最先计算，然后到乘除，最后是加减
	//优先级相同时，从左到右

	//int i =f1()*f2()  我们无法得知f1和f2哪个先调用
	//对于没有指定执行顺序的运算符，如果表达式指向并修改同一个对象
	//这是未指定的行为
	//例：
	int i = 0;
	cout << i << "" << ++i << endl;//这条表达式是未定义的（C++11和C++14）
	//不过在 C++17 及之后的标准下：这是合法且定义良好的行为。

	//形如f() + g()*h() + j()
	//他们既不会改变同一对象的状态，也不执行io任务
	//那么函数的调用顺序不受限制
	//反之，将产生未定义的行为
	
	// &&  ||   ?:    ,这四个运算符是明确规定了求值的顺序

	//建议：
	//1.拿不准的时候就使用括号
	//2.如果改变了某个对象的值，在表达式的其他地方就不要再使用这个运算对象。

	//一元正负号运算符作用于运算对象时返回其副本。
	//原来的对象不会被修改
	i = 1;
	int k = -i;
	cout << "k现在是：" << k << endl
		<< "i现在是：" << i << endl;

	//C++11中整数除法的商向零取整（直接切除小数部分）
	//“向0取整”的意思是：不管小数是多少，统统往靠近 0 的方向走。
	//若除法的结果为-3.33，取整为-3，这样更靠近0
	//余数的符号，永远与被除数（分子）的符号相同。


	//逻辑和关系运算符求值结果都是右值。
	//&&和||都是只有当左侧运算对象无法确定表达式的结果时，才计算右侧对象的值。
	//短路求值

	//关系运算符返回的是bool类型的值
	//关系运算符连写会出现意想不到的问题
	i = 0;
	int j = 1;
	k = 1;
	if (i < j < k) {};//这里若k>1结果永远为真
	if (i < j && j < k) {};//这才是正确的写法


	//《C++ Primer》第147页
	//优先级高到低    运算符	   名称 	 结合性
	//	::作用域解析	左→右
	//()[] ->.函数调用、下标、成员访问	左→右
	//++ -- & *+-!一元运算符（取地址、解引用、正负号）	右→左
	//	.*->*成员指针访问	左→右
	// * / % 乘法、除法、取余	左→右
	// + -加法、减法	左→右
	//	<< >>	位移运算	左→右
	//	< <= > >= 关系运算符  	左→右
	//	== !=	相等性运算符	左→右
	// && 逻辑与	左→右
	// || 逻辑或	左→右
	// = += -= 等	赋值运算符	右→左


	//++前置版本将对象本身作为左值返回
	// 后置版本则将对象原始值的副本作为右值返回
	//对于迭代器（比如 vector<int>::iterator）或大型对象，
	// 后置递增会产生一个临时副本，这意味着额外的内存分配和拷贝构造，代价较大。
	//所以如果只是单纯为了加 1，不关心原来的值，永远优先写 ++i

	//*pbeg++ 等价于 *(pbeg++)


	//位运算符 ~位求反 <<左移 >>右移 &位与 ^位异或 |位或
	//关于符号位如何处理没有明确的规定，所以建议仅将位运算符用于无符号类型。
	//位运算都是将数转化为二进制后计算
	//~位求反是将二进制里的0变1,1变0
	//&位与是两个数的二进制，当对应的一位都为1时，结果才为1
	//|位或是当对应的一位都为0时，结果才是0
	//^位异或是当对应的一位不同时，结果为1，否则为0
	//<<左移 >>右移都是对左侧的对象移动指定位数


	//sizeof()可以返回一个表达式或类型名字所占的字节数（size_t类型）
	//sizeof()也可以返回一个表达式结果类型的大小
	cout << "bool:\t\t" << sizeof(bool) << " bytes" << endl << endl;

	cout << "char:\t\t" << sizeof(char) << " bytes" << endl;
	cout << "wchar_t:\t" << sizeof(wchar_t) << " bytes" << endl;
	cout << "char16_t:\t" << sizeof(char16_t) << " bytes" << endl;
	cout << "char32_t:\t" << sizeof(char32_t) << " bytes" << endl << endl;

	cout << "short:\t\t" << sizeof(short) << " bytes" << endl;
	cout << "int:\t\t" << sizeof(int) << " bytes" << endl;
	cout << "long:\t\t" << sizeof(long) << " bytes" << endl;
	cout << "long long:\t" << sizeof(long long) << " bytes" << endl << endl;

	cout << "float:\t\t" << sizeof(float) << " bytes" << endl;
	cout << "double:\t\t" << sizeof(double) << " bytes" << endl;
	cout << "long double:\t" << sizeof(long double) << " bytes" << endl << endl;

	//显示转换
	//形式：cast-name<type>(expression)
	//cast-name是static_cast   dynamic_cast   const_cast   reinterpret_cast中的一种

	//static_cast最常用的“温和转换”
	//任何具有明确定义的类型转换，只要不包含底层const都可以用static_cast
	j = 5;
	i = 2;
	double slope = static_cast<double>(j) / i;

	//const_cast只能改变运算对象的底层const
	const char* pc="";
	char* p = const_cast<char*>(pc);
	//但通过p写值是未定义的行为

	//reinterpret_cast是最危险的一种转换


	//C++旧式的强制类型转换
	//type (expr); 函数形式的强制类型转换
	//(type) expr; C语言风格的强制类型转换



	return 0;
}