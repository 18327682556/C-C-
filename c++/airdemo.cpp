// airdemo.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include <IOSTREAM>
#include "air.h"
using namespace std;
int main(int argc, char* argv[])
{
	system("color 1E");
	air ap1;
	int i;
	while (1)
	{
		cout << "========航空售票管理程序======" << endl;
		cout << "        1. 增加机票销售信息     " << endl;
		cout << "        2. 从文件中加载销售机票信息         " << endl;
		cout << "        3. 按照航班号查询机票信息   " << endl;
		cout << "        4. 按照客户姓名查询机票信息   " << endl;
		cout << "        5. 修改机票信息   " << endl;
		cout << "        6. 删除机票信息         " << endl;
		cout << "        7. 机票信息存盘         " << endl;
		cout << "        8. 显示所有机票信息         " << endl;
		cout << "        9. 退出系统                 " << endl;
		cout << "================================" << endl;
		cout << "请选择上面的选项(1~8):" << endl;
		cin >> i;
		system("CLS");
		switch (i)
		{
		case 1:ap1.add();break;
		case 2:ap1.load(); break;
		case 3:ap1.findnum();break;
		case 4:ap1.findname();break;
		case 5:ap1.modify(); break;
		case 6:ap1.deleteairport(); break;
		case 7:ap1.save(); break;
		case 8:ap1.showall(); break;
		case 9:exit(1);  break;
		}
	}
	printf("Hello World!\n");
	return 0;
}

