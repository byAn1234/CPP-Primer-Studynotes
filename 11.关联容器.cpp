#include <iostream>
#include<algorithm>
#include<numeric>
#include<functional>
#include<map>
#include<set>
#include<unordered_map>
#include<unordered_set>
#include<utility>//pair定义在这个头文件里
#include "7.类.cpp"
using namespace std;

//multi前缀代表关键字可以重复出现
//按关键字有序保存元素
//map  set  multimap  multiset

//无序集合
//用哈希函数组织的
//unordered_map  unordered_set
//unordered_multimap  unordered_multiset

//如果关键字不在map中
//下标运算符会创建一个新元素

//关联容器不支持push_front和push_back
//关联容器也不支持构造函数或插入操作这些接受一个元素值和一个数量值的操作
//有序关联容器的迭代器都是双向的

//C++11可以对返回值列表初始化
pair<int, string> get_pair()
{
	return { 42, "hello" };//列表初始化
	return make_pair(42, "hello");//返回一个pair对象
	return pair<int, string>();//隐式构造返回值
}

//关联容器还定义了以下类型,可以通过::提取类型的成员
set<string>::value_type v1;//v1是string类型
set<string>::key_type v2;//v2是string类型
map<string, int>::value_type v3;//v3是pair<const string, int>类型
map<string, int>::key_type v4;//v4是string类型
map<string, int>::mapped_type v5;//v5是int类型

//解迭代器的时候会得到一个类型为容器的value_type的值的引用
//对map而言 value_type是pair<const Key, T>类型
//所以map关键字的值是不可以改变的
//对set而言
//set的迭代器是const的 set的关键字也是const的
//set关键字也是不可以改变的
//通常不要对关联容器使用泛型算法 只读算法可以用


bool compareIsbn(const Sales_data& lhs, const Sales_data& rhs) { return lhs.isbn < rhs.isbn; }
size_t hasher(const Sales_data& s) { return hash<int>()(s.isbn); }
bool eqOp(const Sales_data& lhs, const Sales_data& rhs) { return lhs.isbn == rhs.isbn; }
int main11()
{
	//平时写set<Point> s;   其实等于set<Point, std::less<Point>> s;
    //而 std::less<Point> 默认要求：a < b
	//如果定义了一个行为正常的<运算符,就可以用作关键字类型
	
	// 自定义比较器必须满足严格弱序（Strict Weak Ordering）：
	//反自反性：cmp(a, a) 必须为 false。
	//非对称性：如果 cmp(a, b) 为 true，则 cmp(b, a) 必须为 false。
	//传递性：如果 cmp(a, b) 和 cmp(b, c) 都为 true，则 cmp(a, c) 必须为 true。
	//等价传递性：如果 a 和 b 等价（!cmp(a, b) && !cmp(b, a)），b 和 c 等价，则 a 和 c 必须等价。
	
	//错例:    return a.x <= b.x;  用了 <=，违反反自反性
	//永远用 <，不要用 <=
	

	//这里的decltype(compareIsbn)*  加*表示函数指针
	//bookstore(compareIsbn)等效&compareIsbn 因为使用一个函数名字时 它会自动转化为指针
	//bookstore(compareIsbn)：创建bookstore，把比较器对象传进去，multiset 以后就用它来比较
	multiset<Sales_data,decltype(compareIsbn)*> bookstore1(compareIsbn);

	//等价声明:
	//compareType：容器用什么类型的比较器来比较元素。 compareIsbn：具体用哪个函数来比较。
	using compareType = bool (*)(const Sales_data &lhs, const Sales_data &rhs);
    std::multiset<Sales_data, compareType> bookstore2(compareIsbn);


	int v1 = 0, v2 = 1;
	pair<int, int> p1 = make_pair(v1, v2);//make_pair返回一个pair

	//insert 和 emplace在unique-key关联容器的返回值
	std::map<int, std::string> m;
	auto r1 = m.insert({1, "a"});     // pair<iterator, bool> iterator指向插入元素的位置，bool表示是否插入成功
	auto r2 = m.emplace(2, "b");      // pair<iterator, bool>
	auto it1 = m.insert(m.begin(), {3, "c"});      // iterator
	auto it2 = m.emplace_hint(m.begin(), 4, "d");  // iterator
	m.insert({{5, "e"}, {6, "f"}});   // void

	//对于 unique-key 					关联容器
	// insert(value)				pair<iterator, bool>
	// emplace(args...)				pair<iterator, bool>
	// insert(hint, value)			iterator
	// insert(first, last)			void
	// insert(initializer_list)		void
	// emplace_hint(hint, args...)	iterator
	
	//set没有下标[]
	//multimap和multiset没有下标[]，因为它们允许关键字重复
	
	//对map使用下标[]时,如果关键字不存在map会创建一个新元素
	//所以不可以对const的map使用下标

	//访问元素
	//lower_bound和upper_bound不适用于无序容器
	//下标只适用于非const的map和unordered_map
	//.find(k)可以返回一个迭代器,指向第一个关键字为k的元素,如果没有找到返回.end()
	//如果有多个元素有相同关键字,在multimap和multiset中,它们会相邻存储
	//.count(k)返回关键字为k的元素的个数,对于set和map只能是0或1,对于multi-key关联容器可以大于1
	//.lower_bound(k)返回一个迭代器,指向第一个关键字不小于k的元素
	//.upper_bound(k)返回一个迭代器,指向第一个关键字大于k的元素
	//.equal_range(k)返回一个pair,第一个元素是lower_bound(k)的返回值,第二个元素是upper_bound(k)的返回值


	//无序容器在存储上组织为一组桶
	//无序容器的管理操作:《C++ Primer》P.394
	//.bucket_count()返回桶的数量
	//.max_bucket_count()返回桶的最大数量
	//.bucket_size(n)返回桶n中元素的数量
	//.bucket(k)返回关键字为k的元素所在的桶的编号	
	//等等等等

	//无序容器对关键字的要求
	//要提供自己的hash函数 和 ==运算符
	unordered_set<Sales_data, decltype(hasher)*, decltype(eqOp)*> bookstore3(10, hasher, eqOp);


	return 0;
}