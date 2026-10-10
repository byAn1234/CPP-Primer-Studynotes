#include<iostream>
#include<string>
#include<vector>
#include<memory>
using namespace std;
int main12()
{   

    //new在动态内存中分配空间,并返回一个指向该空间的指针
    //delete接受一个动态对象的指针,销毁对象,并释放与之关联的内存
    //C++11智能指针 shared_ptr允许多个指针指向同一个对象,unique_ptr"独占"所指向的对象
    //标准库还定义了名为weak_ptr的伴随类,它是弱引用指向shared_ptr所指向的对象
    //三种类型都定义在memory头文件中,并且都在std命名空间中

    //类似vector 智能指针也是模板,因此要提供指针指向的类型
    //shared_ptr和unique_ptr都支持的操作
    //p作为一个条件判断,若p指向一个对象,则条件为真
    //*解引用  ->等价(*p).mem  get() 返回裸指针；对象释放后该指针悬空，不能再使用。
    //swap(p,q) p.swap(q) 交换p,q中的指针 

    //shared_ptr独有的操作
    //make_shared<T>(args)  返回一个shared_ptr,指向一个动态分配的T对象,并使用args初始化该对象
    //shared_ptr<T> p(q)  p是q的拷贝;此操作会递增 q 所指向对象的引用计数。q中的指针必须能转换成T*
    //p = q    p = q 要求 q 保存的指针能转换成 p 的元素类型,此操作会递减p的引用计数器,递增q的引用计数器;若p的引用计数器为0,则释放p所指向的对象
    //p.unique()  若p.use_count() == 1,则返回true,否则返回false
    //p.use_count()  返回与p共享对象的智能指针数量;可能很慢,主要用于调试

    shared_ptr<int> p1 = make_shared<int>(42);//指向一个值为42的int的shared_ptr
    shared_ptr<string> p2 = make_shared<string>(10, '9');//指向一个值为"9999999999"的string的shared_ptr
    
    //进行拷贝和赋值的时候,每个shared_ptr对象都会记录有多少个其他shared_ptr指向相同的对象
    auto p3 = make_shared<int>(42);//p3指向的对象只有p3一个引用者
    auto p4(p3);//p3和p4指向相同的对象,此对象有两个引用者,p3和p4

    //shared_ptr关联的计数器,叫做引用计数
    //一旦一个shared_ptr的计数器变为0,它就会自动释放自己管理的对象
    auto r1 =make_shared<int>(42);//r1指向的对象只有r1一个引用者
    auto q1 =make_shared<int>(1);
    r1 = q1;//给r1赋值,使r1指向另一个地址,递增q1引用数,递减r1引用数,r1引用数为0,释放r1所指向的对象


    //直接管理内存 new 和 delete
    string *ps1 = new string("hello");//动态分配一个string对象,并用"hello"初始化它
    const int *pi1 = new int(0);//动态分配一个int对象,并用0初始化它,如果分配失败会抛出类型为bad_alloc的异常
    vector<int> *pv1 = new vector<int>{0,1,2,3,4,5};//动态分配一个vector对象,并用列表初始化它
    int *pi2 =new (nothrow)int(0);//加一个nothrow参数,如果分配失败,返回一个空指针而不是抛出异常

    //内置指针(非智能指针)管理的动态对象,在被显式地释放之前,会一直存在
    //传递给delete的指针必须指向一个动态分配的对象或者是一个空指针
    //释放一个非new分配的内存,或者将相同的指针值释放多次,都是未定义行为
    delete ps1;//释放ps1所指向的string对象
    delete pi1;//释放pi1所指向的int对象,const动态对象不能修改,但可以 delete 释放
    delete pv1;//释放pv1所指向的vector对象
    delete pi2;//释放pi2所指向的int对象

    //接受指针参数的智能指针构造函数是explicit的,因此不能将一个内置指针隐式转换为智能指针
    //shared_ptr<int> p5 = new int(42);//错误,不能将一个内置指针隐式转换为shared_ptr
    shared_ptr<int> p6(new int(42));//正确,显式调用shared_ptr的构造函数

    p6.reset(new int(100));//释放p6所指向的对象,并使p6指向一个新分配的int对象,值为100
    p6.reset();//释放p6所指向的对象,并使p6变为空指针
    //p6.reset(q,d); 令p6指向q所指向的对象,并在释放该对象时调用d指定的删除器

    //不要混合使用普通指针和智能指针
    //不要用智能指针的.get()返回的指针来初始化另一个智能指针,因为这样会导致两个智能指针管理同一个对象,从而产生未定义行为

    //即使程序块过早结束,智能指针也会在离开作用域时自动释放所管理的对象,从而避免内存泄漏
    //例:
    //shared_ptr<connection> p(&conn, [] (connection* p){ disconnect(*p); });
    //利用智能指针管理一个connection对象,当p离开作用域时,会调用lambda表达式中定义的删除器,从而断开连接
    //这样有效地避免了内存泄露

    //unique_ptr"拥有"它指向的对象,某个时刻只能有一个unique_ptr指向一个给定的对象,当unique_ptr被销毁时,它指向的对象也会被销毁
    //因此unique_ptr不支持普通的拷贝和赋值操作
    //但赋值和拷贝一个将要被销毁的unique_ptr是允许的
    //unique_ptr没有类似make_shared的函数,(C++14 起有 std::make_unique)可以用直接初始化的方式创建unique_ptr
    unique_ptr<int> p7(new int(42));//p7指向一个动态分配的int对象,值为42

    //unique_ptr独特的操作
    //unique_ptr<objT,delT> p(new objT , fcn); u会使用一个类型为delT的可调用对象释放它的指针
    //release() 作用是：放弃对对象的所有权，返回裸指针，但不销毁对象。
    //p7.release();//错误,release不会释放内存,且我们丢失了指针
    auto p8 =p7.release();//正确,但必须记得delete p8
    delete p8;


    //weak_ptr 
    //weak_ptr绑定到shared_ptr时不会改变shared_ptr的计数,
    //当最后一个shared_ptr被销毁时,即使有weak_ptr指向该对象,对象也会被释放
    //weak_ptr的操作
    //w.reset();
    //w.use_count(); 与w共享对象的shared_ptr的数量
    //w.expired(); 在 w.use_count() == 0 时返回 true，否则返回 false。
    //w.lock(); 若w.expired为true,返回一个空shared_ptr;否则返回一个指向w对象的shared_ptr

    
    //让new分配一个数组,需要在类型名后面加一个方括号
    //方括号内必须是整形,但不必是常量
    int *pia1 = new int[10];//默认初始化
    int *pia2 = new int[10]();//初始化为0
    int *pia3 = new int[10]{1,2,3,4,5,6,7,8,9,10};//列表初始化 C++11
    //释放动态数组
    delete []pia1;
    delete []pia2;
    delete []pia3;

    //使用unique_ptr管理new分配的动态数组
    unique_ptr<int[]> up1(new int[3]());
    cout << "up1[0]是:" << up1[0] << endl;
    up1.reset();

    //shared_ptr不直接支持动态数组,如果要用要自定义删除器
    shared_ptr<int> sp1(new int[10],[](int* p) {delete [] p;});//用lambda当删除器


    //allocator类定义在<memory>头文件里
    //它帮助我们将内存分配和对象构造分离开来
    allocator<string> alloc1;//可以分配string的allocator对象
    auto const p9 =alloc1.allocate(10);//分配10个未初始化的string

    //.allocate(n) 分配一段原始的,未构造的内存,保存n个类型为T的对象
    //.deallocate(p,n) 释放从指针p中地址开始的内存,这个内存保存了n个类型为T的对象 p必须是allocate返回的指针
    //.construct(p,args) p必须是一个类型为T*的指针,指向一个原始内存,arg被传递给类型为T的构造函数,用来在p指向的内存中构造一个对象
    //.destroy(p) p为T*类型的指针,此算法对p指向的对象执行析构函数

    //C++20中std::allocator的construct和destroy都被移除,可用 allocator_traits
    //allocator分配未构造的内存
    //所以必须用construct构造对象
    //auto q2 =p9;//q2指向最后构造的元素之后的位置
    //alloc1.construct(q2++);//*q2为空字符串
    //alloc1.construct(q2++,10,'c');//*q2为cccccccccc
    //alloc1.construct(q2++,"hi");//*q2为hi

    //用完对象后必须对每一个构造的元素调用destroy销毁它们
    //while(q2!=p9) alloc1.destroy(--q2);

    //元素被销毁后,可以归还这部分内存
    alloc1.deallocate(p9,10);

    //allocator的伴随算法 《C++ Primer》P429
    //uninitialized_copy(b,e,b2);    uninitialized_fill(b,e,t)



    return 0;
}