#include <iostream>
using namespace std;

//拷贝控制操作: 拷贝构造函数  拷贝赋值运算符  移动构造函数  移动赋值运算符  析构函数
//可以用 =default来要求编译器生成合成的版本

//如果构造函数的第一个参数是自身类类型的引用,且任何额外参数都有默认值,此构造函数是拷贝构造函数
//拷贝构造函数通常不应该是explicit的
//拷贝初始化会在以下情况发生:
// 1.使用=时
// 2.将对象作为对象传递给非引用类型的形参时
// 3.用花括号列表初始化一个数组中的元素或一个聚合类的成员时 等等

//拷贝控制三/五法则
//三法则(Rule of Three):如果一个类需要析构函数,它通常也需要拷贝构造和拷贝赋值



class HasPtr
{
public:
	HasPtr(const std::string &s = std::string()) : ps(new std::string(s)), i(0) {}

    //拷贝构造函数
	HasPtr(const HasPtr &hp) : ps(new std::string(*hp.ps)), i(hp.i) {}

    //拷贝赋值运算符 利用operator重载了=
	HasPtr& operator=(const HasPtr &hp)
	{
        //先new再delete
        //好处:处理了自赋值的问题  如果new抛异常 this对象完全没被修改 仍然是原来的有效状态 这叫异常安全
		std::string *new_ps = new std::string(*hp.ps);//深拷贝
		delete ps;
		ps = new_ps;
		i = hp.i;
		return *this;
	}

    //析构函数
	~HasPtr()
	{
		delete ps;
	}

private:
	std::string *ps;
	int i;
};


//阻止拷贝  iostream类就是阻止拷贝的
//通过将拷贝构造函数和拷贝赋值运算符定义为删除的函数阻止拷贝 C++11
//与 =default 不同  =delete必须出现在函数第一次声明的时候
//我们也可以对任意一个函数使用 =delete
//但是析构函数不能是删除的成员
//合成的拷贝控制成员可能是删除的
struct NoCopy
{
	NoCopy() = default;//合成的默认构造函数
	NoCopy(const NoCopy&) = delete;//阻止拷贝
	NoCopy &operator=(const NoCopy&) = delete;//阻止赋值
	~NoCopy() = default;//合成的默认析构函数
};


//“行为像值的类”和“行为像指针的类”它们的区别在于：拷贝一个对象时，到底是复制了一份独立的数据，还是让两个对象共享同一份数据。
//类型				   拷贝时的行为	
//行为像值的类			深拷贝：每个对象拥有独立的资源副本
//行为像指针的类		浅拷贝：多个对象共享同一份资源

//行为像指针的类
class HasPtr1
{
public:
	friend void swap(HasPtr1&, HasPtr1&);

	HasPtr1(const std::string& s = std::string()) :ps(new std::string(s)), i(0), use(new size_t(1)) {}
	HasPtr1(const HasPtr1& hp) :ps(hp.ps), use(hp.use), i(hp.i) { ++*use; }
	// HasPtr& operator=(const HasPtr& rhs)
	// {
	// 	//先递增右侧运算对象的引用计数
	// 	//处理了自赋值的问题
	// 	++*rhs.use;
	// 	if (--*use == 0)
	// 	{
	// 		delete ps;
	// 		delete use;
	// 	}
	// 	ps = rhs.ps;
	// 	i = rhs.i;
	// 	use = rhs.use;
	// 	return *this;
	// }


	//利用拷贝并交换的技术实现的拷贝赋值运算符
	//参数列表里应该不是引用类型
	//利用了拷贝生成的副本来进行交换
	//自动处理了自赋值的问题
	//而且是异常安全的
	HasPtr1& operator=(HasPtr1 rhs)
	{
		swap(*this,rhs);
		return *this;
	}

	//拷贝并交换赋值运算符和移动操作
	//添加移动构造函数
	HasPtr1(HasPtr1 &&p) noexcept : ps(p.ps), i(p.i),use(p.use)
	{
		p.ps = nullptr;p.use = nullptr;
	}

	//赋值运算符既是移动赋值运算符, 也是拷贝赋值运算符


	~HasPtr1()
	{
		if (--*use == 0)
		{
			delete ps;
			delete use;
		}
	}
private:
	std::string *ps;
	int i;
	size_t *use;
};

inline
void swap(HasPtr1& lhs, HasPtr1& rhs)
{
	//这里的应该写swap, 而不是std::swap
	//因为如果存在特定类型的swap版本, 其匹配程度优于std中定义的版本,swap的调用会与之匹配 
	//如果不存在类型特定的swap版本, 则会使用std中的版本
	//原因在《C++ Primer》P706
	using std::swap;
	swap(lhs.ps, rhs.ps);
	swap(lhs.i, rhs.i);
	swap(lhs.use, rhs.use);
	std::cout << "call swap(HasPtr& lhs, HasPtr& rhs)" << std::endl;
}


//拷贝控制示例 《C++ Primer》P460
//动态内存管理类《C++ Primer》P464



int main13()
{
	//对象移动
	//为了支持移动操作, 新标准加入了一种新的引用类型: 右值引用
	//右值引用是必须绑定到右值的引用
	//通过&& 获得右值引用
	//右值引用通常绑定到临时对象或将要销毁的对象，也可以绑定到 std::move 转换后的左值
	//右值引用可以绑定到 要求转换的表达式 字面常量 或是返回右值的表达式
	//但是右值引用不可以绑定到一个左值上

	int i =42;
	int &r = i;
	//int &&rr = i; //错误 不可以把右值引用绑定到一个左值上
	//int &r2 = i*2; //错误 i*2是一个右值
	int &&rr2 = i*2; //正确
	//int &&rr3 = rr2; //错误, 不能将一个右值引用直接绑定到一个变量上, 即使这个变量也是右值引用类型

	//可以利用move函数 显式地将一个左值转换成对应的右值引用类型
	int &&rr3 = std::move(rr2); //move定义在头文件utility中
	//“移后源对象”（moved-from object）是指：一个对象被 std::move 移动资源之后的状态
	//对一个左值使用move 意味着承诺: 除了对rr2赋值或者销毁, 我们将不再使用它

	//可以销毁移后源对象, 也可以赋予新的值, 但不能使用一个移后源对象的值

    return 0;
}

class StrVec
{
public:
	//移动构造函数
	//noexcept 可以通知标准库我们的函数不抛出任何异常
	//必须在类头文件的声明中和定义中都指定 noexcept
	StrVec(StrVec &&s) noexcept 
	: elements(s.elements), first_free(s.first_free), cap(s.cap)
	{
		//令s进入这样的状态, 对其运行析构函数就是安全的
		s.elements = s.first_free = s.cap =nullptr;
	}
	//由于移动构造函数窃取资源, 通常不会分配任何资源, 因此移动操作通常不会抛出异常
	//当编写不会抛出异常的移动操作时, 应该将此事通知标准库 noexcept

	StrVec &operator=(StrVec &&rhs) noexcept;

private:
	int* elements;
	int* first_free;
	int* cap;

};

StrVec &StrVec::operator=(StrVec &&rhs) noexcept
{
	//移动赋值运算符也应该能够正确处理自赋值
	//直接处理自赋值
	if(this!= &rhs){
		//这里我没写StrVec的free, 故会报错
		//free();//释放已有元素
		elements = rhs.elements;
		first_free = rhs.first_free;
		cap = rhs.cap;

		//将rhs置于可析构的状态
		//编写一个移动操作时, 必须确保移后源对象进入一个可析构的状态
		rhs.elements = rhs.cap = rhs.first_free = nullptr;
	}
	return *this;
}
//如果一个类没有移动操作, 类会使用对应的拷贝构造函数来代替移动操作
//只有当一个类没有定义任何自己版本的拷贝控制成员
//且类的每个非static数据成员都可以移动时
//编译器才会为他合成移动构造函数或移动赋值运算符

//用拷贝构造函数代替移动构造函数几乎肯定是安全的


//更新三/五法则:
//如果一个类定义了任何一个拷贝操作,它就应该定义所有五个操作


//移动迭代器 C++11
//一个迭代器解引用一般返回指向元素的左值, 移动迭代器解引用则是生成一个右值引用
//make_move_iterator() 可以将一个普通迭代器转化成移动迭代器
//只有确定算法为一个元素赋值或将其传递给一个用户定义的函数后不再访问它时
//才能将移动迭代器传递给算法

//小心使用移动操作


//右值引用和成员函数
//可以为成员同时提供拷贝和移动版本
//void push_back(const X&)
//void push_back(X&&)

//为了指出this可以指向一个左值/右值, 可以在参数列表后放置一个引用限定符(&或&&)
//Foo &operator=(const Foo &rhs) &
//如果同时用const 和 引用限定函数
//限定符必须跟随在const后面
//Foo someMem() const &;

//引用限定符也可以区分重载版本

//如果一个成员函数有引用限定符, 则具有相同参数列表的所有版本都必须有引用限定符
