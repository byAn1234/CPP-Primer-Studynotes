#include<iostream>
#include<string>
#include<map>
#include<functional>
#include"7.类.cpp"
using namespace std;
//当一个重载的运算符是成员函数时, 它的第一个运算对象绑定在隐式的this上
//我们可以重载大部分的运算符 《C++ Primer》P491
//只能重载已有的操作符,
//对于一个重载的运算符, 其优先级和结合性与对应的内置类型类似
//也可以像普通的函数(或成员函数)那样调用成员运算符函数 operator+(num1,num2); data1.operator+=(data2);

//因为使用重载的运算符本质上是函数调用
//所以&& || , 等等符号的运算对象求值顺序/短路求值的规则都不能被保留
//故不建议重载这些符号

//关于将运算符定义成成员函数还是非成员函数的准则
// = [] () ->运算符必须是成员
// 复合赋值运算符一般是成员, 但并非必须
// 改变对象状态的运算符或与给定成员密切相关的运算符 ++ -- 解引用等等 通常是成员
// 具有对称性的运算符 如算数 相等性 关系 位运算符等, 通常应该是普通的非成员函数

//重载<< 
//输出运算符的第一个形参是一个非常量ostream对象的引用
//ostream是非常量的原因是向流写入内容会改变流的状态
//第二个形参一般是一个常量的引用
//输出运算符主要用于打印内容, 而不是控制格式
//所以输出运算符不应该打印换行符
ostream &operator<<(ostream &os, const Sales_data &item)
{
    os << item.isbn << " " << item.units_sold <<" "
       << item.revenue << " " ;
     return os;
}
//与iostream标准库兼容的输入输出运算符必须是普通的非成员函数
//如果是类的成员函数, 会有以下的情况:
// Sale_data data;
// data << cout; 


istream &operator>>(istream &is, Sales_data &item)
{
    double price;
    is >> item.bookNo >> item.units_sold >> price;
    if(is) //检查输入是否成功
       item.revenue = item.units_sold * price;
    else
       item = Sales_data();//输入失败: 对象被赋予默认的状态
    return is;
}

//输入运算符必须处理输入可能失败的情况, 输出运算符不需要

//如果存在唯一一种逻辑可靠的<定义, 则应该考虑为这个类定义<运算符
//如果类同时包含==,则当且仅当<的定义和==产生的结果一致时才定义<运算符

//复合运算符一般是类的成员函数

//下标运算符必须是成员函数
//下标运算符一般定义两个版本, 返回普通引用, 返回常量引用

//通常将递增递减运算符定义成类的成员
//应该为类同时定义前置和后置两个版本
//StrBlobPtr& operator++();//前置运算符
//StrBlobPtr operator++(int);//后置运算符
//后置运算符定义里的int不被使用, 只是用来区分前置版本和后置版本
//前置版本应该返回一个引用
//后置版本应该返回一个值

//箭头运算符->的重载是非常特别的重载
//重载的箭头运算符operator-> 应返回指针，或返回一个也重载了 operator-> 的类类型对象
//重载->不是把箭头当成普通二元运算符
//而是让编译器先调用你写的 operator->()
//拿到一个指针（或另一个带 operator-> 的对象）
//再用它去做普通的 -> 成员访问

//函数调用运算符()必须是成员函数
//如果类定义了调用运算符, 则该类的对象被称为函数对象
//函数对象常常作为泛型算法的实参
//lambda是函数对象

//标准库定义的函数对象
//定义在头文件<functional>里
//plus< >  negate< >  modulus< >  equal_to< >等等 《C++ Primer》P510
//可以用标准库对象实现对比指针里的内容
//vector<string *> nameTable;
//sort(nameTable.begin(),nameTable.end(),
//    [](string *a, string *b){return *a < *b;});
//
//等价于: sort(naTable.begin(),nameTable.end(), less<string*>())
//标准库规定指针的less是定义良好的

//可调用对象:
//函数, 函数指针, lambda表达式, bind创建的对象, 重载了()的类
int add(int i, int j){return i+j;}
auto mod = [](int i, int j){return i%j;};
struct divide{
    int operator()(int denominator, int divisor){
        return denominator/divisor;
    }
};
//以上的类型各不相同, 却有同一种调用形式:
//int(int,int)  接受两个int, 返回一个int
//可以定义一个函数表来存储指向这些可调用对象的指针
//map<string, int(*)(int, int)> binops;
//binops.insert({"+", add});    //正确
//binops.insert({"%", mod});    //错误,lambda的类型不是函数指针，
                                //但在需要函数指针的上下文中可转换, 有捕获时不能转换

//为了解决以上问题, C++标准库定义了function类型(在头文件<functional>里)
//如果出现重载函数导致无法直接将函数名字存入function
//可以通过存储函数指针解决
// int(*fp)(int,int) = add;
//binops.insert({"+", fp});

int main14()
{
    //当把运算符定义成成员函数时,左侧运算对象必须是运算符所属的一个对象
    string s1 = "world";
    string s2 = s1 + "!";//正确, 可以把const char* 加到一个string
    string s3 = "hi" + s1;//如果+是string的成员, 则产生错误
    //如果+是string成员 上一行等价于 "hi".operator+(s1);
    //如果+是普通的非成员函数 则等价于 operator+("hi",s1);

    function<int(int,int)> f1 = add;
    cout<<f1(4,2)<<endl; //打印6
    function<int(int,int)> f2 = [](int i, int j){return i*j;};
    cout<<f2(4,2)<<endl; //打印8
    function<int(int,int)> f3 = divide();
    cout<<f3(4,2)<<endl; //打印2

    //利用function重新定义map
    //定义函数表
    map<string, function<int(int,int)>> binops =
    {
        {"+", add},                             //函数指针
        {"-", std::minus<int>() },              //标准库函数对象
        {"/", divide()},                        //用户定义的函数对象
        {"*", [](int i, int j){return i*j;}},   //未命名lambda
        {"%", mod}                              //命名了的lambda
    };

    //调用add(10,5);
    binops["+"](10,5);


    return 0;
}


//类类型转换(又叫用户定义的类型转换)
//类型转换运算符
//类型转换函数一般形式:  operator type() const;
//类型转换函数必须是类的成员函数
class SmallInt{
public:
    SmallInt(int i = 0): val(i)
    {
        if(i<0||i>255)
        throw std::out_of_range("Bad SmallInt value");  
    }

    //类型转换函数
    operator int() const {return static_cast<int>(val);}
    // SmallInt si = 3; 
    // si + 3;            //隐式的类型转换

    //显式的类型转换函数explicit   C++11
    explicit operator double() const {return static_cast<double>(val);}
    // SmallInt si = 3; 
    // static_cast<double>(si) + 3.0;  //显式地请求类型转换

private:
    std::size_t val;

};

//应该避免过度使用类型转换函数
//避免有二义性的类型转换
