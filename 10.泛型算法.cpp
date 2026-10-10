#include <iostream>
#include<vector>
#include<string>
#include<list>
#include<array>
#include<iterator>
#include<algorithm>
#include<numeric>
#include<functional>
using namespace std;
int main10()
{
	//find的用法
	int val = 4;
	vector<int> vec = { 1,2,3,4 };
	auto result = find(vec.cbegin(), vec.cend(), val);
	cout << (result == vec.cend() ? "NoFound": "Found") << endl;
	
	//只读算法
	// 对于只读算法最好用cbegin和cend
	//这里的0是初始值，也决定了函数使用哪个加法以及返回值类型
	int sum = accumulate(vec.cbegin(), vec.cend(), 0);
	cout << "sum=" << sum << endl;

	vector<string> str1 = { "1","2","3","4"};
	//这里必须用string("")显示地说明是string
	//如果不加string()会显示const char*没有+运算符
	string strSum = accumulate(str1.cbegin(), str1.cend(), string(""));
	cout << "strSum=" << strSum << endl;

	//equal算法可以比较两个序列是否一致
	vector<int> vec2 = { 1,2,3,4 };
	bool	 result2 = equal(vec.cbegin(), vec.cend(), vec2.cbegin());
	//像equal这样只接受单一迭代器来表示第二个迭代器的算法
	//都假定第二个序列和第一个序列一样长
	cout << "result2=" << result2 << endl;
	//如果序列元素是 C 风格字符串，
	// equal 比较的是指针地址；
	// 如果是 std::string，
	// 则比较内容。

	//fill算法填充容器
	fill(vec.begin(), vec.end(), 1);//将vec中每个元素都变成1
	cout << "Now vec=";
	for (int a :vec)
	{
		cout << " " << a;
	}
	cout << endl;

	//算法不会检查目标范围是否足够大，写越界是未定义行为。
	//fill_n(dest , n , val);从dest迭代器开始，写n个val
	//要确保容器的位置足够大，可以容纳写入的元素

	//back_inserter是插入迭代器，可以保证有足够的元素空间容纳数据
	//back_inserter定义在iterator头文件
	//back_inserter接受指向容器的引用，返回一个与该容器绑定的插入迭代器
	//当我们通过这种迭代器赋值时，会调用push_back

	vector<int> vec3;
	auto it = back_inserter(vec3);//it是back_insert_iterator类型
	*it = 1;//vec3中现在有一个元素1
	
	fill_n(back_inserter(vec3), 9, 1);//再添加9个1到vec3中
	cout << "Now vec3:";
	for (const int& a : vec3){cout << " " << a;}
	cout << endl;

	//拷贝算法copy
	constexpr size_t Size = 3;
	array<int, Size> arr1 = { 1,1,1 };
	array<int, Size+1> arr2;//使用拷贝算法要保证目的序列至少要包含与输入数列一样多的元素
	//copy返回的是其目的位置迭代器的值，即it2指向arr2尾元素之后的位置
	auto it2 = copy(arr1.cbegin(), arr1.cend(), arr2.begin());
	*it2 = 2;
	cout << "arr2:";
	for (const int& a : arr2) { cout << " " << a; }
	cout << endl;

	//算法会提供”拷贝“版本
	//replace算法
	vector<int> l1 = { 1,2,3 };
	replace(l1.begin(), l1.end(), 1, 2);//把所有1改成2
	cout << "l1=";
	for (const int& a : l1) { cout << " " << a; }
	cout << endl;

	vector<int> l2;
	replace_copy(l1.begin(), l1.end(), back_inserter(l2), 3, 2);//把l1中的3改2，并将结果拷贝到l2，l1不变
	//因为l2现在没有任何元素，所以应该使用插入迭代器，自动调用push_back
	cout << "Now l1=";
	for (const int& a : l1) { cout << " " << a; }
	cout << "Now l2=";
	for (const int& a : l2) { cout << " " << a; }
	cout << endl;


	//使用unique消除重复数字
	//因为算法不能执行容器操作，所以要用erase删除
	sort(l1.begin(), l1.end());
	auto end_unique = unique(l1.begin(), l1.end());
	l1.erase(end_unique, l1.end());

	cout << "unique l1：";
	for (const int& a : l1) { cout << " " << a; }
	cout << endl;


	//stable_sort核心特点是：
	//排序后，相等元素的相对顺序保持不变
	
	//sort更快，stable_sort 稍慢
	
	//谓词
	//谓词有一元谓词和二元谓词
	//sort的一个重载版本第三个参数就是谓词
	//find_if接受两个代表范围的迭代器，第三个参数也是谓词
	//find_if会对每一个元素调用谓词，返回指向第一个满足谓词的元素的迭代器，若无，返回尾迭代器
	//partition 是一个重排算法：它按照一个谓词，把区间里的元素分成两组——满足谓词的放前面，不满足的放后面。

	//lambda表达式
	//lambda要在捕获列表捕获它在的函数内的局部变量 从而可以使用局部变量
	//格式：
	// 
	// [捕获列表](参数列表) mutable noexcept -> 返回类型 {函数体}
	// 
	//mutable noexcept是可选的
	// -> 返回类型：可选。不写时由 return 语句自动推导。
	
	//可调用对象（callable object）是一个宽泛概念：
	// 任何能像函数一样用 () 调用的东西。
	// 也就是只要 f(args...) 这种写法合法，f 就可以叫可调用对象。
	

	auto f = []() {cout << "42" << endl; };//一个lambda表达式
	f();//调用
	
	vector<string> str2 = { "1","12","123","1234","12345" };
	cout << "输入要在str2中搜索多大的字符串：" << endl;
	int sz = 0;
	cin >> sz;
	auto wc = find_if(str2.begin(), str2.end(),
		[sz](const string& a)//可以用逗号来捕获更多局部变量，（值捕获）被捕获的变量是在 lambda 创建时被拷贝
		{return a.size() == sz; });
	if (wc == str2.end())
	{
		cout << "不存在" << endl;
	}
	else
	{
		cout << *wc << endl;
	}

	 //lambda的函数体中也可以直接使用定义在当前函数外的名字，
	 //如cout cin（这些定义在iostream中）
	//捕获列表只用于局部非static的变量，
	//lambda可以直接使用局部static变量和在它所在函数之外的名字

	//引用捕获
	//当被捕获的对象无法被拷贝时（如ostream对象），可以用引用捕获
	size_t v1 = 42;
	auto f1 = [&v1] {return v1; };
	v1 = 0;
	auto j = f1();//j的值为0，f1保存v1的引用，而非拷贝

	//函数也可以返回lambda，可调用对象，或者一个类对象
	//如果函数返回lambda，则此lambda不能包含引用捕获
	//当以引用方式捕获一个变量时，必须保证在lambda执行时，变量是存在的
	//尽量保持lambda的变量捕获简单化
	//避免捕获指针或引用

	//隐式捕获
	//在捕获列表中写一个&表示引用捕获
	//写一个=表示值捕获
	//也可以混合地使用隐式和显式捕获 例： [& , c]
	//混用时，捕获列表中的第一个元素必须是&或=
	//此符号指定了默认的捕获方式

	//如果希望改变被捕获的变量，需要加上关键字mutable
	//mutable允许你修改按值捕获的变量副本
	//不过如果想修改外部变量，通常用引用捕获，不需要 mutable
	//当想要给lambda定义返回值类型时，应该用尾置类型


	//bind函数 定义在<functional>头文件中
	//bind的调用形式：
	// auto newCallable = bind(callable, arg_list);

	//newCallable本身是一个可调用对象，arg_list是一个逗号分隔的参数列表，对应给定的callable的参数
	//即调用newCallable时，newCallable会调用callable，并传递给它arg_list中的参数
	//arg_list中形如 _n 的名字，是占位符

	//利用bind可以将一些基于lambda的调用，改成用函数
	//名字 _n定义在placeholders命名空间
	//placeholders命名空间也定义在<functional>中
	using  std::placeholders:: _1;

	//以下形式可以使得所有来自placeholders中的名字可用
	using namespace std::placeholders;
	// auto g = bind(f,a,b,_2,c,_1);
	//调用g(X,Y);实际上是调用 f(a,b,Y,c,X);
	
	//如果想给bind传递一个对象而又不拷贝它
	//就必须使用标准库ref函数 , ref和cref都定义在<functional>中
	// bind(print, ref(os), _1, ' ')   


	//<iterator> 提供了插入迭代器、流迭代器、反向迭代器、移动迭代器等迭代器适配器。
	//插入迭代器
	//back_inserter   front_inserter    inserter
	//只有容器支持push_front时 才可以使用front_inserter     back_inserter同理
	vector<int> vec4;

	auto it3 = inserter(vec4, vec4.begin());
	*it3 = 1;

	//以上两个等效于
	auto it4 = vec4.insert(vec4.begin(), 1);
	++it4;//it4 已指向新元素，++it4 后指向新元素之后

	
	//front_inserter生成的迭代器和 inserter生成的迭代器完全不一样
	list<int> lst = { 1,2,3,4 };
	list<int> lst2, lst3;
	copy(lst.cbegin(), lst.cend(), front_inserter(lst2));
	copy(lst.cbegin(), lst.cend(), inserter(lst3,lst3.begin()));
	cout << "lst2:";
	for (const int& a : lst2) { cout << a << " "; };//front_inserter会将插入的元素顺序颠倒
	cout << endl << "lst3:";
	for (const int& a : lst3) { cout << a << " "; };
	cout << endl;


	//iostream迭代器
	//只有定义了>> 和 << 的类型才分别可以使用istream_iterator和ostream_iterator
	//istream_iterator读取输入流   ostream_iterator向一个输出流写数据
	cout << "输入int类型的数据:" << endl;
	istream_iterator<int> in_iter(cin);//从cin读取int
	istream_iterator<int> eof;  //默认初始化 创建了一个istream尾后迭代器
	vector<int> vec5;
	//一个绑定到流的迭代器 一旦其关联的流遇到文件尾或遇到IO错误 迭代器的值就与尾后迭代器相等
	while (in_iter!=eof)
	{
		vec5.push_back(*in_iter++);
	}

	cin.clear();
	istream_iterator<int> in_iter2(cin);
	//迭代器范围构造vec6 范围构造函数在内部做了++first，所以不需要上一个构造一样写++
	vector<int> vec6(in_iter2, eof);

	ostream_iterator<int> out_iter(cout," ");//输出后都会加一个空格
	//利用copy打印vec
	cout << "vec5:";
	copy(vec5.cbegin(), vec5.cend(), out_iter);
	cout << endl << "vec6:";
	copy(vec6.cbegin(), vec6.cend(), out_iter);
	cout << endl;


	//反向迭代器 rbegin rend
	vector<int> vec7 = { 1,2,3,4,5 };
	sort(vec7.rbegin(), vec7.rend());//传递反向迭代器 让vec7递减排序

	//需要既支持++也支持--的迭代器 来定义反向迭代器
	//所以forward_list和流迭代器不可以创建反向迭代器

	//利用base()成员可以将反向迭代器转换成普通的迭代器


	//5个迭代器类别，以及每类迭代器所支持的操作。
	//输入迭代器 : == , != , ++, *, ->
	//输出迭代器 : ++, *
	//前向迭代器 : == , != , ++, *, ->
	//双向迭代器 : == , != , ++, --, *, ->
	//随机访问迭代器 : == , != , <, <= , >, >= , ++, --, +, +=, -, -=, *, ->, iter[n] == *(iter + n)

	//list和forward_list提供了几个成员函数算法
	//sort  merge  remove  reverse 和 unique
	//链表独有的成员函数算法作用于链表时会比通用版本好得多

	//链表还有splice成员




	return 0;
}