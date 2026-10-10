#include <iostream>
#include <fstream>
#include <sstream>
//iostream是从流中读取和写入数据的标准库
//fstream是文件流库，用于处理文件的输入输出
//sstream是字符串流库，用于在内存中操作字符串
//IO对象无法拷贝和赋值 
using namespace std;


//访问和操作流的条件状态 《C++ Primer》第五版 P. 279
//iostate badbit failbit eofbit goodbit
//IO库定义了4个iostate类型的constexpr值，表示特定的位模式，分别表示流的4种状态。

//一旦一个流进入了错误状态，后续的IO操作都会失效。
//可以使用clear()函数来清除流的错误状态。
//cin.good() 会在流处于良好状态时返回true。
//cin.fail() bad() eof会在对应错误位被置位时返回true。
//实际上将流当做条件使用时等价于!fail()

//流对象的rdstate成员返回一个iostream值，对应流当前的状态。
//setstate操作将给定条件位置位，表示发生了对应的错误

//每个输出流都有一个与之关联的缓冲区
//用来报错程序的读写数据
//导致缓冲区刷新（数据真正写到输出设备或文件）的操作有：
//1.程序正常结束
//2.缓冲区满了
//3.操作符如endl
//4.用操作符unitbuf()设置流的状态，来清空缓冲区
//默认情况下，cerr是设置unitbuf的
//5.一个输出流关联到另一个流
//当读写到被关联的流时，关联到的流会被刷新
//6.flush和ends也可以刷新缓冲区
//flush刷新不输出额外的字符，ends插入一个空白字符再刷新
//如果程序崩溃，输出缓冲区不会刷新

//文件模式《C++ Primer》第五版 P. 286
//每个流对象都有一个与之关联的文件模式，表示流对象如何打开文件
//in以读方式打开文件
//out以写方式打开文件，默认会截断文件（清空内容）
//app每次写操作前均会定义到文件末尾
//ate打开文件后，立即定位到文件末尾，不影响后续写操作的位置（和 app 不同）
//trunc截断文件，	把文件长度清零（内容全部删除）
//binary以二进制方式打开文件
//ofstream 默认带 trunc，所以每次打开都会清空原文件。
//要想保留被ofstream打开的文件内容，必须显式加 app 或 binary
//fstream 默认要求文件已存在（因为带了 in），如果想新建文件，必须显式加 out 或 trunc



int main8()
{
	auto old_state = cin.rdstate(); //保存流的状态
	cin.clear(); //清除流的状态
	//process_input(cin); //使用cin进行输入处理
	cin.setstate(old_state); //恢复流的状态

	//带参数的clear函数可以将流的状态设置为指定的值
	cin.clear(cin.rdstate() & ~cin.failbit & ~cin.badbit);//将failbit和badbit清除，但保留其他状态位

	cout << unitbuf << "1";//unitbuf操作符，所有输出操作后都会立即刷新缓冲区
	cout << nounitbuf << "1";//回到正常的缓冲方式

	
	//关联输入输出流 tie
	//标准库将cin和cout关联到同一个流，cin的输入操作会刷新cout的缓冲区
	cin.tie(nullptr);//解除cin关联的流
	cin.tie(&cout); //将cin和cout关联到同一个流
	cin.tie();//返回cin关联的流的指针,	如果没有关联流，则返回空指针
	

	//fstream中定义的成员《C++ Primer》第五版 P. 283
	fstream fstrm1;//创建一个未绑定的文件流对象
	string s;
	fstream fstrm2(s);//创建一个文件流对象，并将其绑定到名为s的文件上，s可以是一个string对象或C风格的字符串
	//fstream fstrm3(s,mode);//创建一个文件流对象，并将其绑定到名为s的文件上，并使用mode指定的模式打开文件
	fstrm1.open(s);//打开名为s的文件，并将其绑定到fstrm1上
	                         //如果调用open失败，流的状态会被置为failbit
	fstrm1.close();//关闭与fstrm1绑定的文件
	fstrm1.is_open();//检查fstrm1是否成功打开，返回bool值


	//iostream类型是基类，fstream类型是派生类，fstream对象可以使用iostream的成员函数
	//如果有函数需要使用iostream类型的参数，可以传入fstream(或者sstream)对象


	stringstream strm;//创建一个未绑定的字符串流对象
	stringstream strm2(s);//strm2是一个sstream对象，保存string s的一个拷贝
	strm.str();//返回strm中保存的string对象的拷贝
	strm.str(s);//将strm中保存的string对象替换为s的拷贝

	return 0;
}