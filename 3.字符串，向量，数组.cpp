#include<iostream>
#include<string>
#include<vector>
#include<cctype>
using namespace std;
//位于头文件的代码不应该使用using声明

int main3()
{
	// ========== 3.1 string ==========
	//string的初始化方式
	string s1;//默认初始化为空字符串
	string s2 = "Hello";//拷贝初始化
	string s3("World");//直接初始化
	string s4(10, 'a');//直接初始化，s4为"aaaaaaaaaa"
	string s5 = s2;//拷贝初始化
	string s6(s3);//拷贝初始化
	string s7 = s2 + " " + s3;//拷贝初始化，s7为"Hello World"
	//使用等号就是拷贝初始化，使用括号就是直接初始化
	//执行读取操作时，string会自动忽略开头的空格和换行符等，直到遇到第一个非空白字符为止

	string word{ "0" };
	//	while (cin>>word){cout<<word<<endl;}//读取未知量的string对象

		//控制台里按 Ctrl + Z 再按 回车 来发送 EOF。
		//两个 while 循环是顺序执行的：第一个循环读取所有单词直到 EOF，之后 cin 进入失效状态
	cin.clear(); // 清除 cin 的错误状态，使其可以继续使用

	string line{ "0" };
	//	while (getline(cin, line)) {cout<<line<<endl;	}//可以利用getline函数读取一行字符串，直到遇到换行符为止
	cin.clear();

	//line.empty();//判断字符串是否为空，会返回一个布尔类型的值
	//line.size();//返回字符串的长度
	//string类的size()函数会返回一个size_type类型的数（其实就是无符号整型的别名）
	 //所以不要将size()函数与int类型的值混用，会出意想不到的问题
	 //例:
	 // int n =-1;
	 //line.size()<n  
	 //这条语句会返回true，
	 //因为line.size()返回的是一个无符号数，-1会被转换为一个很大的正数

	 //string的比较（大小写敏感）
	 //如果两个string对象的内容相同，则它们相等
	 //如果两个string对象的内容不同，则它们不相等
	 //如果长度不等，且较短的string对象的内容与较长的string对象的前面部分相同，则较短的string对象小于较长的string对象
	 //如果两个string在某些对应的位置上不一致，则对比第一对相异字符

	 //string使用加法时，必须保证每个加法操作的两边至少有一个是string对象，不能两个都是字符串字面值
	 //因为为了与C语言兼容，字符串字面值的类型是const char*，而不是string对象
	 //例：
	 //string s = s1+ " ,"+"hello";   正确，等价于string temp = s1 + " ,"; string s = temp + "world";
	 //string s ="hello"+","+s1;   错误，两个字符串字面值相加会报错

	 //C++兼容了C的标准库，命名格式为：XXX.h（C语言里的）——> cXXX（C++里的）
	 //如C++中的cctype头文件包含了C语言里的ctype.h头文件的内容
	 //cctype头文件中定义的一些函数可以帮忙处理sting的字符

	 //处理字符串里的每个字符可以用C++11的范围for循环
	 //范围for循环的好处是不用写下标、不用写迭代器，代码极简且不会越界。
	 //格式：
	 //for (声明变量 : 表达式 / 容器) {
	 //	              循环体
	 //}
	 // 编译器会默默把它变成：
	 //for (auto it = vec.begin(); it != vec.end(); ++it) {
	 //	auto& x = *it; // 这里就是解引用迭代器
	 //	...
	 //	}
	 //所以遍历过程中，绝对不能改变容器的容量！！！（比如 push_back 或 erase）
	//如果循环体中只读，可以不使用引用
	//若需要修改元素，则必须声明为引用类型，否则会拷贝一份副本。

	//cctype 中的函数（如 toupper）返回值是 int
	string s8 = "Hello World";
	int num = 0;
	cout << "s8是：";
	for (char& c : s8) {
		c = toupper(c);//toupper函数可以将小写字母转换为大写字母
		cout << c << " ";
		num++;
	}
	cout << "s8的长度是：" << num << endl;

	//如果想访问string中的某个字符，可以使用下标运算符[]或者at()函数
	//string的下标运算符[]和at()函数都可以用来访问字符串中的字符
	//下标运算符[]不会检查下标是否越界，at()函数会检查下标是否越界，如果越界会抛出异常
	//[]是从0开始计数的（s[s.size()-1]就是最后一个字符），at()函数也是从0开始计数的
	//所以使用[]应该检查该位置是否有值
	//可以设下标的类型为string::size_type，可以确保下标不会小于0


	// ========== 3.3☆vector容器☆ ==========
	//vector是一个类模版
	//编译器根据模版创建类或函数的过程叫做实例化
	//通常可以创建一个空的vector，运行时再添加具体的值
	//列表初始化
	vector<string> s9{ "Hello", "World", "C++" };

	//vector比较的规则与string比较的规则相同

	//不可以用下标运算符为vector添加元素，因为下标运算符只能访问已经存在的元素
	//可以用push_back()函数为vector添加元素


	//3.4☆迭代器☆
	vector<int> v1{ 1, 2, 3, 4, 5 };
	auto it1 = v1.begin();//it1是一个迭代器，指向v1的第一个元素
	auto it2 = v1.end();//it2是一个迭代器，指向v1的最后一个元素的下一个位置
	//end成员返回的迭代器被称为“尾后迭代器”，它并不指向容器中的任何元素
	//只需读无需写的对象最好用const_iterator类型的迭代器
	//C++11引入了cbegin与cend成员函数，返回的迭代器是const_iterator类型的迭代器
	auto it3 = v1.cbegin();//it3是一个const_iterator类型的迭代器，指向v1的第一个元素

	//迭代器的运算符有：*  （解引用）、++（前置递增）、--（前置递减）
	// ==（相等）、!=（不相等） ->（成员访问）
	//(*it).member  等价于  it->member
	//迭代器相减，结果为两个迭代器之间的距离，返回值类型different_type

	//mid = (beg + end) / 2;	           编译错误（迭代器不能相加）
	//mid = beg + (end - beg) / 2;	   标准写法（先算距离，再移动）
	// (end - beg) 返回的是一个整数，表示两个迭代器之间的距离

	//指针（Pointer）：是内存地址。
	// 它是一个整数（存储的是物理内存的门牌号），直接指向计算机内存中的某个位置。
	// 它是 C / C++ 与硬件打交道的“底层工具”。

	//	迭代器（Iterator）：
	// 是容器元素的抽象位置。它是一个“类对象”（封装了运算符），
	// 定义了一种遍历容器的通用算法协议。
	// 它不关心内存具体在哪里，只关心“当前在哪个元素”。


	//3.5☆数组☆
	//数组声明如 a[d]，a是名字，d是数组的维度
	//数组的维度必须是一个常量表达式，且必须大于0
	//字符串字面值，末尾会有一个隐式的空字符\0（C++为了标记字符串结束用的）
	//所以字符数组的维度会比看上去的多1
	//char c[]实际上是C风格的字符串
	char cha1[] = "Hello";//这里实际上是char cha1[6]
	char cha2[] = { 'H','e','l','l','o' };//列表初始化，没有空字符char cha2[5]
	//数组的内容不允许拷贝给其他数组作为初始值
	//也不允许用数组给其他数组赋值

	//可以通过从内向外阅读来理解数组的声明
	int arr[10];
	int (*Parray)[10] = &arr;//Parray是指向含有10个整数的数组
	int* ptrs[10];
	int *(&arry)[10] = ptrs;//arry是数组的引用，该数组有10个指针


	//关于size_t
	//几乎所有标准库的“长度/数量”返回的都是 size_t
	//size_t 本质上就是 unsigned int 或 unsigned long long 的“别名”（typedef）
	//size_t具体取决于你的电脑是 32 位还是 64 位。
	//size_t 保证能装下当前系统支持的最大内存对象尺寸。
	//在 32 位系统上：size_t 就是 unsigned int（4 字节，最大值约 42 亿）。
	//在 64 位系统上：size_t 就是 unsigned long long（8 字节，最大值约 1844 亿亿）。

	//数组中的元素也可以通过范围for语句和下标访问
	cout << "cha2中有:";
	for (char c : cha2) {
		cout << c << " ";
	}
	//使用数组下标时通常定义成size_t类型
	constexpr size_t array_size = 10;
	int ia[array_size] = {};//这样写更安全，更好维护

	//用到数组名字的地方，编译器会自动将其替换为指向数组首元素的指针
	int *intp = ia;//等价于int *intp =&ia[0];
	//不过使用decltype关键字时，转换不会发生
	decltype(ia) ia2 = {};//这里的ia2是10个整数组成的数组

	//与迭代器类似，指针也可以通过++来指向数组中的下一个元素
	// 若int ia[10] = {};
	// 可以通过int *e =&ia[10]，得到指向尾元素下一个位置的指针
	//尽管可以通过计算得到尾后指针，但极易出错
	//C++11中可以通过begin，end函数得到指针
	int* pbeg = begin(ia);
	int* plast = end(ia);
	cout << "\n";

	//与迭代器类似
	//指针与整数相加，结果仍是指针
	//指针与指针相减，结果是指针之间的距离（有正有负）
	//指针相减的类型是名为ptrdiff_t的标准库类型，与size_t一样定义在cstddef头文件中
	//ptrdiff_t是带符号的类型

	//C 风格字符串函数（来自C语言的遗产）
	//	这部分函数用于处理以 '\0' 结尾的字符数组（C风格字符串），使用前需要包含 <cstring> 头文件。
	//	strlen(str) : 计算字符串长度，空字符不计算
	//	strcpy(dest, src) 和 strncpy(dest, src, n) : 复制字符串。
	//	strcat(dest, src) : 连接两个字符串。
	//	strcmp(str1, str2) : 比较两个字符串。
	//	strchr(str, ch) : 在字符串中查找字符。
	//传入此类函数的指针必须指向空字符结束的数组，否则会产生未定义的结果

	//vector不能初始化数组，数组也不能初始化数组
	//但可以用数组初始化vector容器
	vector<int> v2(begin(ia), end(ia));
	cout << "v2:";
	for (int i : v2)cout << i << " ";
	cout << endl;
	//也可以用数组的一部分初始化vector
	vector<int> v3(begin(ia), end(ia)-2);
	cout << "v3:";
	for (int i : v3)cout << i << " ";
	cout << endl;


	//3.6☆多维数组☆
	//C++中没有多维数组，通常说的多维数组实际上是数组的数组
	int ia3[3][4] = {
		{1,1,1,1},
		{2,2,2,2},
		{3,3,3,3}
	};
	//实际上里面的花括号没必要写，但这样写更加直观

	//使用范围for循环处理多维数组时
	//除了最内层的循环外，其他所有循环的控制变量都应该是引用类型


	return 0;
}