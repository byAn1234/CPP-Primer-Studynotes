#include <iostream>
#include<list>
#include<vector>
#include<array>
#include<forward_list>
using namespace std;
//C++ 标准库中所有的“范围”都是左闭右开的，即 [first, last)

//顺序容器有
//vector, deque, list, forward_list, array, string
//vector:动态数组，支持随机访问，尾部插入和删除效率高，头部插入和删除效率低
//deque:双端队列，支持随机访问，头尾插入和删除效率高，中间插入和删除效率低
//list:双向链表，支持双向遍历，插入和删除效率高，但不支持随机访问
//array:静态数组，支持随机访问，大小固定，不能动态扩展
//forward_list:单向链表，支持单向遍历，插入和删除效率高，但不支持随机访问 迭代器不能--

//一个迭代器范围是[begin,end)
//两个迭代器 begin 和 end需满足以下条件：
//它们指向同一个容器中的元素，或者是容器最后一个元素之后的位置。
//我们可以通过反复递增 begin 来到达 end。换句话说，end 不在 begin 之前。

//容器初始化为另一个容器的拷贝时，两个容器的类型和元素类型必须相同
//但接受两个迭代器创建拷贝的构造函数，只需要元素的类型能够相互转换，容器类型和元素类型可以不同

//赋值运算后两者的大小都和右边容器的原大小相同
//array可以赋值，但不允许用 花括号包围的值列表赋值
//swap可以交换两个容器的元素，速度一般比赋值快
//swap没有交换元素，而是交换了两个容器内部的数据结构
//元素不被移动意味着迭代器，引用，指针在swap操作后不会失效
//但string调用swap后迭代器，引用，指针会失效
//swap两个array会交换元素

//所有容器都支持!= 和==，除了无序关联容器外的所有容器都支持关系运算符（> < >= <=）
//关系运算符的比较机制与string类似

//C++11
//push_back 和 emplace_back 是 C++ 容器（如 vector）的两个尾部插入函数。
//对于简单类型，两者没差别；
// 但对于复杂类型（如 string、自定义类），emplace_back 能省掉一次拷贝或移动，性能更优，但不一定永远更优
// push_back push_front insert分别对应emplace_back emplace_front emplace 
// emplace是使用参数在容器管理的内存空间中直接构造函数
// push_back则是将对象拷贝到容器中
// c.emplce_back();//会直接调用默认构造函数

//insert 是"在指定位置之前插入"       要注意是在“之前”
// insert可以在容器的特点位置添加元素，将元素插入到迭代器的前一个位置
//insert(p,n,t); 会在迭代器p处插入n个t，返回新加入的第一个数的迭代器
//insert(p,b,e);会在迭代器p处插入迭代器b和e间的元素，返回新加入的第一个数的迭代器
//若容器为空，返回p

//front和back函数分别返回容器的首元素和尾元素的引用
//forward_list没有back函数
//调用front和back之前必须检查有没有元素
//下标[]和at只支持string vector deque array
//这些返回的都是元素的引用

//pop_back （forward_list不支持）
//pop_front （vector和string不支持）
//erase(pos)	返回指向被删除元素之后元素的迭代器；删末尾则返回 end()
//erase(first, last)	返回指向 last 原来位置元素的迭代器

//删除元素之前，必须保证它们是存在的
//删除deque中除首尾位置之外的任何元素会使得迭代器，引用和指针失效，
//指向vector或string中删除点之后位置迭代器，引用和指针也会失效
//如果在deque首尾添加元素，迭代器会失效，引用和指针不受影响
//list和forward_list删除元素时，只有指向被删除元素的迭代器、引用、指针失效，添加元素不会
//删除元素可能使尾后迭代器失效，所以不要保存end()，而是在循环中反复调用

//forward_list没有定义insert emplace erase 
//而是定义了insert_after（在指定位置之后插入）   emplace_after   erase_after
//forward_list也定义了before_begin，返回一个首前
//insert_after返回最后一个插入元素的迭代器，若范围为空，则返回p
//emplace_after返回一个指向新元素的迭代器
//erase_after(p)删除p之后的元素，erase_agter(b,e)删除be之间的元素，返回一个指向被删元素之后的元素的迭代器
//若无这样的迭代器，就返回尾后迭代器

//resize可以改变容器大小

//管理容量:
//capacity和reserve只适用于vector 和 string 
//shrink_to_fit只适用于vector string 和 deque
//shrink_to_fit可以让容器的capacity()减少到与size()相同大小
//capacity() 可以知道不重新分配内存空间的话，可以保存多少元素
//reserve(n) 可以分配容纳n个元素的空间，reserve不影响容器中元素的数量
//而resize()只改变元素个数，不改变容量
//shrink_to_fit在具体实现中可能被忽略，无法保证一定会退回内存空间

//关于string的操作《C++primer》P320
//substr()函数返回string，可以用于分割string
//std::string s;
//s.assign("hello");                 // s = "hello"
//s.assign(3, 'a');                  // s = "aaa"
//s.assign("abcdef", 2);             // s = "ab"  取前 2 个字符
//s.assign(std::string("abcdef"), 1, 3); // s = "bcd"  从下标 1 开始取 3 个
//s.assign(other.begin(), other.end());  // 用迭代器范围赋值
//s.assign({ '1', '2', '3' });         // s = "123"
//append是string在末尾插入的简写式
//replace是string调用erase和insert的简写形式
//to_string  stoi  stol stoul等等操作可以实现string和其他类型的转换

//size_t的使用场景
//数组 / 容器的下标		与 size() 返回值类型一致
//循环计数（遍历容器）	避免有符号 / 无符号比较警告
//接收 size() / length() 返回值	类型完全匹配
//sizeof 的结果		sizeof 的返回类型就是它
//内存大小、字节数		表达“尺寸”的语义
//位运算、哈希值		无符号数做位运算更安全

//容器适配器 stack queue priority_queue《C++Primer》P329

int main9()
{

	list<string>  a = { "a","b","c","d" };
	//不以c开头的成员函数是重载过的
	//非常量调用不是c开头的成员函数时，返回的是iterator版本
	//常量调用不是c开头的成员函数时，返回的是const_iterator
	vector<int> v1;
	const vector<int> v2;
	auto it1 = v1.begin();
	auto it2 = v2.begin(), it3 = v1.cbegin(), it4 = v2.cbegin();
	//it1 是 vector<int>::iterator
	//it2，it3 和 it4 是 vector<int>::const_iterator

	auto  vit1 = a.begin();//list<string>::iterator it1 = a.begin();
	auto vit2 = a.rbegin();//list<string>::reverse_iterator it2 = a.rbegin();
	auto vit3 = a.cbegin();//list<string>::const_iterator it3 = a.cbegin();
	auto vit4 = a.crbegin();//list<string>::const_reverse_iterator it4 = a.crbegin();

	//只有顺序容器(不包括array)的构造函数能接受大小参数
	vector<int> v3(5);//有5个元素
	vector<int> v4(5,10);//有5个值为10的元素

	//array的大小是固定的
	//定义array时，必须指定类型和大小
	array<int, 42> arr1;//保存42个int的数组
	array<int, 42> arr2 = { 1,2,3 };//列表初始化
	//array支持拷贝，但容器类型和元素的类型大小都要一样
	arr1 = arr2;

	//assign允许从不同但相容的类型赋值
	list<string> names;
	vector<const char*> oldstyle;
	//names = oldstyle;错误
	names.assign(oldstyle.begin(), oldstyle.end());

	//等价于slist1.clear();
	//	slist1.insert(slist1.begin(), 10, "Hi");
	list<string> slist1(1);
	slist1.assign(10, "Hi");


	//insert(pos, value)		插入单个元素，返回指向它的迭代器
	//	insert(pos, count, value)		插入 count 个 value，返回指向第一个新元素的迭代器（C++11 前返回 void）
	//	insert(pos, first, last)		插入迭代器范围，返回指向第一个新元素的迭代器（C++11 前返回 void）
	//	insert(pos, { a, b, c })		插入初始化列表，返回指向第一个新元素的迭代器
	list<string> lst;
	string word;
	auto iter = lst.begin();
	while (cin>>word)
	{
		iter = lst.insert(iter, word);//等价于push_front
	}

	//在单向链表中，要修改一个节点，必须知道它前驱节点的地址
	// 所以 forward_list 提供了一个 before_begin() 迭代器
	// 用于在链表头部进行操作
	forward_list<int> flst = { 1,2,3,4,5,6,7,8,9 };
	auto prev = flst.before_begin();
	auto curr = flst.begin();
	while (curr!=flst.end())
	{
		if (*curr % 2)
		{
			curr = flst.erase_after(prev);
		}
		else
		{
			prev = curr;
			++curr;
		}
	}



	return 0;
}

//迭代器类别：一切的基础
//
//先搞清楚迭代器有几种“等级”，高级的能做低级的所有事：
//
//能力				|	输入	|	输出	|  前向	|  双向	|	随机访问
//读 * it			|	✓	|		|	✓	|	✓	|	✓
//写 * it			|		|	✓	|	✓	|	✓	|	✓
//++it				|	✓	|	✓	|	✓	|	✓	|	✓
//--it				|		|		|		|	✓	|	✓
//it + n / it[n]	|		|		|		|		|	✓
//< > 比较			|		|		|		|		|	✓
//
//输入：只能读，只能往前走一次。
//输出：只能写，只能往前走一次。
//前向：能读能写，能反复走同一段路。
//双向：还能往回走（--）。
//随机访问：能跳着走（it + n），像指针一样。
//
//所有容器都提供 iterator 和 const_iterator。const 对象只能用 const_iterator，它只能读不能写。
//
//序列容器
//
//容器			| 迭代器类型	|						支持运算									| 关键特点
//vector		| 随机访问	| []、at()、push_back、pop_back、中间 insert / erase				| 连续存储，尾部快，中间慢
//string		| 随机访问	| 同 vector，还有字符串专用操作										| 专门存字符的 vector
//deque			| 随机访问	| []、push_front / back、pop_front / back						| 两端都快，中间慢，不连续
//list			| 双向		| push_front / back、pop_front / back、insert / erase（任意位置）	| 双向链表，没有[]，访问第 n 个要一步步走
//forward_list	| 前向		| push_front、pop_front、insert_after / erase_after				| 单向链表，没有 --，没有 size()
//array			| 随机访问	| []、at()、size()												| 固定大小，不能增删
//
//关键区别：只有 vector、string、deque 支持随机访问迭代器，所以只有它们能用 it + n、it1 - it2、 < 比较。list 和 forward_list 想找中间元素，只能一步步 ++ 过去。
//
//	关联容器（有序，底层红黑树）
//
//	容器				| 迭代器类型 | 查找 / 插入 / 删除	| 关键特点
//	set				| 双向		| O(log n)			| 元素即键，自动排序，不允许重复
//	multiset		| 双向		| O(log n)			| 同 set，但允许重复
//	map				| 双向		| O(log n)			| 键值对，键唯一，按 key 排序
//	multimap		| 双向		| O(log n)			| 同 map，但一个键可以对应多个值
//
//	所有有序关联容器都只提供双向迭代器，没有随机访问。你不能写 s.begin() + 5，只能 ++ 一步步走。
//	它们支持 find、count、lower_bound、upper_bound、equal_range，复杂度都是 O(log n)。
//
//	set 的迭代器是 const 的，不能通过迭代器改元素，否则会破坏树的顺序。map 的迭代器可以改 value，但不能改 key。
//
//	无序关联容器（哈希表）
//
//	容器					| 迭代器类型	| 平均查找	| 关键特点
//	unordered_set		| 前向		| O(1)		| 哈希存储，不排序，不允许重复
//	unordered_multiset	| 前向		| O(1)		| 允许重复
//	unordered_map		| 前向		| O(1)		| 键值对，键唯一
//	unordered_multimap	| 前向		| O(1)		| 一个键可对应多个值
//
//	它们只提供前向迭代器，没有反向迭代器，因为顺序本来就是乱的。
//	unordered_set 的 iterator 和 const_iterator 都是 const 的，不能改元素。
//	哈希表最坏情况会退化到 O(n)，但平均是 O(1)。
//
//	容器适配器（不是容器，没有迭代器）
//
//	适配器				| 默认底层容器| 支持操作							| 迭代器
//	stack				| deque		| push、pop、top、empty、size			| 无
//	queue				| deque		| push、pop、front、back、empty、size	| 无
//	priority_queue		| vector	| push、pop、top、empty、size			| 无
//
//	这三个是适配器，不是真正的容器。它们不提供迭代器，所以不能遍历，也不能和 STL 算法一起用。
//	stack 只能看栈顶，queue 只能看队头和队尾，priority_queue 只能看优先级最高的元素。想遍历自己把元素弹出来
//
//	复杂度速查表
//
//	操作			| vector	| deque		| list	| map / set	| unordered_ *
//	随机访问[i]	| O(1)		| O(1)		| O(n)	| O(n)		| O(n)
//	尾部插入		| 均摊 O(1)	| 均摊 O(1)	| O(1)	| —			| —
//	头部插入		| O(n)		| O(1)		| O(1)	| —			| —
//	中间插入		| O(n)		| O(n)		| O(1) *| O(log n)	| O(1)均摊
//	查找			| O(n)		| O(n)		| O(n)	| O(log n)	| O(1) 平均
//	删除			| O(n)		| O(n)		| O(1) *| O(log n)	| O(1) 均摊
//
//	* list 的 O(1) 插入 / 删除前提是你已经拿到了那个位置的迭代器；找位置本身要 O(n)。
//
//	选择建议
//
//	想随机访问、尾部增删 → vector
//	想两端都快 → deque
//	想中间频繁插入删除 → list
//	想自动排序、快速查找 → set / map
//	想最快平均查找、不在乎顺序 → unordered_set / map
//	只想用栈 / 队列 / 优先队列 → stack / queue / priority_queue，但别想遍历