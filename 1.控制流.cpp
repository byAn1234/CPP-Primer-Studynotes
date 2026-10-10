#include <iostream>
//包含来自标准库的头文件应该用<>尖括号
//不属于标准库的头文件用""引号
using namespace std;
int main1()
{
    //endl的作用是插入一个换行符（\n），把光标移到下一行
    //并刷新输出缓冲区，将缓冲区内容立即写入设备（如屏幕）
    cout << "输入两个数:" << endl;
    int v1 = 0, v2 = 0;
    cin >> v1 >> v2;
   cout << "两数之和为：" << v1 + v2 << endl;

    //除了cout和cin
    //还有cerr（用来报告错误）写到cerr的数据不被缓冲
    //clog（生成日志）

   //cin 是一个 istream 对象，
   // 内部维护了一个状态标志（类型为 ios_base::iostate）
   // 用来表示流是否正常。你随时可以用成员函数检查：
   //goodbit	一切正常（值为0）	默认状态
   //eofbit	到达文件末尾（End - Of - File）	读取到 EOF（如 Ctrl + Z / Ctrl + D）时设置
   //failbit	发生可恢复的错误	类型不匹配（如输入字母给 int）、或 getline 读满预定长度未遇分隔符
   //badbit	发生不可恢复的严重错误（如流损坏）	极少见，通常是系统级错误
   //出错后要用 cin.clear() 清除错误状态，用 cin.ignore() 丢弃缓冲区中的错误字符。
   //行为：跳过所有前导空白字符（空格、制表符 \t、换行符 \n 等），
   // 然后读取下一个非空白字符，直到遇到下一个空白字符停止。
   //留下什么：分隔符（空白字符）不会被提取，它会留在输入流中，等待下一次读取。


   //cin.get()（无参版本）
   // 行为：读取一个字符（包括换行符、空格、制表符等），不跳过任何字符。
   //返回值：读取的字符的 ASCII 码（int 类型），如果遇到 EOF 则返回 EOF（通常为 - 1）。
   // 留下什么：它提取了这个字符，所以流中该字符被移走。


   //cin.get(char* s, streamsize n, char delim = '\n')（带参数）
   //  行为：从流中读取最多 n - 1 个字符，存入 s 指向的字符数组，并在末尾自动添加 '\0'。
   //    不跳过前导空白：从当前字符开始读取（第一个字符可能是空格或换行）。
   //    停止条件：
   //    已经读取了 n - 1 个字符；
   //    遇到了分隔符 delim（默认是换行 '\n'）。
   //    分隔符的处理：不提取分隔符，它仍然留在流中（下次读取会看到它）。
   //    错误状态：如果遇到 EOF 还没有读任何字符，则设置 eofbit；
   // 一般不会因读满而设置 failbit（但若 n <= 1 可能设置，但很少用）.


   // 全局函数 std::getline(istream&, string&, char delim = '\n')
   //行为：读取一行（或直到分隔符），存入 std::string 对象。
   //不跳过前导空白（从当前位置开始读）。
   //分隔符处理：提取并丢弃分隔符（与 cin.getline 相同）。
   //错误状态：如果读取到最大字符数（string 自身可动态增长，所以几乎不会发生），
   //若遇到 EOF 则设置 eofbit；一般不会设置 failbit（除非发生严重错误）。


    //函数	                            跳过前导空白	遇到分隔符停止     提取分隔符	      读满字符数是否设 failbit	             适用类型
    //cin >>                                 跳过	     是（空白）	          不提取	        类型不匹配时设 failbit	         内置类型 / string
    //cin.get() (无参)	                     不跳过	      无分隔符概念        	提取字符	             无	                      单个字符
    //cin.get(buf, n, delim)	            不跳过	       是（默认换行）	 不提取	             不设置（除非n <= 1等）  	C字符串（字符数组）
    //cin.getline(buf, n, delim)	        不跳过	        是（默认换行）	 提取并丢弃	            会设置	                        C字符串
    //std::getline(cin, str, delim)	        不跳过	        是（默认换行）	 提取并丢弃	             很少（string可扩容）         	std::string


  // 陷阱：混用 cin >> 和 getline
  //     int age;
  //  string name;
  //  cin >> age;             // 用户输入 "25\n"，换行符留在流中
  //  getline(cin, name);  // 因为流中第一个字符就是换行符getline 
                                        //  立即读取到空字符串（它读取并丢弃换行），所以 name 变成 ""



    //while
    //花括号包裹的内容叫做语句块
    cout << "两数之间的数字有：" << endl;
    int minVal = v1 < v2 ? v1 : v2;
    int maxVal = v1 > v2 ? v1 : v2;
    while (minVal <= maxVal) {
        cout << minVal << " ";
        ++minVal;
    }
    cout << endl;

    //for求和
    int sum = 0;
    for (int i = 1; i <= 10; i++)//i仅在for循环中存在
    {
        sum += i;
    }
    cout << "1到10的求和为:" << sum << endl;

    // cin >> 返回流对象，
    // 通过检测流的状态，若正常则为true，
    // 当遇到文件结束符（EOF）或类型不匹配（比如输入字母但变量是 int）时，
    // 流的状态位会置为失效（failbit 或 eofbit），
    // 此时转换为 bool 为 false。
   
    //Windows系统Ctrl+Z输入文件结束符

    int currVal = 0, val = 0;   // 准备两个盒子：currVal 装"当前正在统计的数"，val 装"新读进来的数"
    if (cin >> currVal) {       // 先从键盘读第一个数，放进 currVal。如果成功（确实读到了数），才进入 if 执行
        int cnt = 1;            // 既然读到了第一个数，那这个数目前出现了 1 次（就是它自己）
        while (cin >> val) {    // 这是个循环，每次从键盘读一个数放进 val，只要还能读到数，就继续循环
            if (currVal == val) {   // 如果新读到的数（val）和当前统计的数（currVal）一样
                ++cnt;              // 那么这个数的出现次数 +1
            }
            else {                // 如果新读到的数（val）和当前统计的数（currVal）不一样了
                // 说明当前这个数（currVal）的连续出现到此为止，可以输出了
                cout << currVal << "出现了" << cnt << "次" << endl;
                currVal = val;      // 把"当前统计的数"换成这个新数（val）
                cnt = 1;            //  新数的出现次数重置为 1（刚读到的这一次）
            }
        }
        cout << currVal << "出现了" << cnt << "次" << endl;//打印最后一个数字
    }

 

    system("pause");//这行代码依赖WIN的命令行不是标准C++
                                //可以改写成cin.get()来暂停窗口
    return 0;
}
