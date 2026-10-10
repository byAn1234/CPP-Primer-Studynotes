#include<iostream>
#include<vector>
#include<string>
#include<stdexcept>//包含了try和throw
using namespace std;

//检查一个vector是另一个vector的前缀
bool is_prefix(const vector<int>& lhs, const vector<int>& rhs)
{
	if (lhs.size() > rhs.size())
		return is_prefix(rhs, lhs);//这有一层递归，巧妙地防止了数组越界
	for (unsigned i = 0; i != lhs.size(); ++i)
		if (lhs[i] != rhs[i])
			return false;
	return true;
}


int main5()
{

	//while
	//if
	vector<string> scores = { "F","D","C","B","A","A++" };
	int Num1 = 0;
	string result = "";
	cout << "输入成绩：" << endl;

	while (true) {  // 无限循环，直到输入合法才 break
		cout << "请输入 0~100 的数字: ";
		cin >> Num1;

		//检查输入流是否失败（比如输入了字母）
		if (cin.fail()) {
			cout << "输入无效，请输入数字！" << endl;
			cin.clear();          // 清除错误状态
			cin.ignore(1000, '\n'); // 丢弃错误输入（直到换行符）
			                                   //1000 是硬编码。若用户输入超长（超过 1000 字符）
											   // 残留的字符仍会留在缓冲区，影响下次读取
			continue;              // 重新循环
		}

		//检查数字是否在范围内
		//try语句块和throw处理异常
		try {
			if (Num1 < 0 || Num1 > 100) {
				throw out_of_range("要0~100内的数字！");
			}
			// 如果没抛异常，说明输入合法，跳出循环
			break;
		}
		catch (const out_of_range& e) {
			cout  << e.what() << endl;
			//这里不 break，继续循环让用户重新输入
		}
	}
	
	if (Num1 < 60)
	{
		result += scores[0];
	}
	else if (Num1 == 100)
	{
		result += scores[5];
	}
	else
	{
		result += scores[(Num1 - 50) / 10];
		if ((Num1 % 10) <= 3) result += "-";
		else if ((Num1 % 10) >= 7)result += "+";
	}
	cout << "你的成绩评分为：" << result << endl;

	//swich


	//范围for语句
	//for (declaration : expression) 
	//      statement
	//expression 表示的必须是一个序列 拥有能返回迭代器的begin()和end()
	//declaration定义一个变量，序列中的每一个元素都能转化成该变量的类型
	vector<int> v1 = { 1,2,3,4,5 };
	for (auto& a : v1) a *= 2;//让v1中的每一个元素都乘以2
	for (auto a : v1) cout << a<< " ";//打印v1中的每一个元素

	//范围for来自与之等价的for循环：
	for (auto beg = v1.begin(); beg != v1.end(); ++beg) {
		auto& a = *beg;
		a *= 2;
	}
	//所以范围for中不能增加或减少容器的元素

	//do while 先执行后检查条件
	//条件中使用的变量必须定义在循环体之外


	//break负责终止离它最近的while    do while     for或switch语句
	//并从这些语句之后的第一条语句开始执行

	//continue语句跳过当前迭代中剩余的语句，并立即进入下一次迭代条件判断

	//goto 可以无条件跳转到同一函数内的另一条语句
	//尽量不要在程序中用goto
	//它会破坏程序的结构化，且几乎总能被循环或函数调用替代
	//goto会使得程序难以理解和修改


	//try语句块和异常处理
	//throw表达式
	int a1 = 1, a2 = 1;
	if (a1 != a2) {
		throw runtime_error("数字不同");//抛出一个异常
	}
	//抛出一个异常将终止当前函数
	// 并把控制权转移给能处理该异常的代码
	//该异常是类型runtime_error的对象
	//runtime_error是标准库异常类型中的一种
	//必须初始化runtime_error的对象，给它一个string或者C风格的字符串

	//try语句块格式：
	//try{
	//    program_statements
	//}  catch (exception-declaration){
	//            handler-statements
	//}  catch (exception-declaration){
	//            handler-statements
	//}  .........

	//exception头文件定义了最通用的exception，它只报告异常不提供额外信息
	//stdexcept头文件定义了几种常用的异常类《C++Primer》第五版176页
	//new头文件定义了bad_alloc
	//type_info头文件定义了bad_cast
	//terminate是一个标准库函数，当异常没有被捕捉时调用
	//terminate终止当前程序执行



	return 0;
}