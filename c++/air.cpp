// air.cpp: implementation of the air class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "air.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

air::air() {
	myfirst = NULL;
}

air::air(int anum, char aname[], char adate[], char atime[], float aoprice, float adiscount, float aaprice, int atype) 
{
	myfirst = new airport(anum, aname, adate, atime, aoprice, adiscount, aaprice, atype);
}

air::~air()      //air类析构函数的实现
{
	airport *next = myfirst, *temp;
	while (next != NULL)
	{
		temp = next;
		next = next->getnext();
		delete temp;
	}
	myfirst = NULL;
}
//加载飞机信息
void air::load() {
	int anum, atype;
	char aname[20], adate[20], atime[20];
	float aoprice, adiscount, aaprice;
	ifstream fin("airport.txt", ios::in);
	if (fin) {
		while (fin.good()) {
			fin >> anum >> aname >> adate >> atime >> aoprice >> adiscount >> aaprice >> atype;
			if (!(fin.eof()))
				insert(anum, aname, adate, atime, aoprice, adiscount, aaprice, atype);
		}
		fin.close();
		cout << endl << "存储在文件中的机票信息已加载到系统中" << endl;
	}
	else
		cout << "不能打开目标文件:" << endl;
}
//增加飞机信息
void air::add() {
	int tmpnum, number1, number2;
	airport *p = myfirst;
	if (p == NULL)
	{
		cout << "目前无飞机信息，请输入飞机航班号:";
		cin >> tmpnum;
		input(tmpnum);
	}
	else
	{
		if (p->getnext() == NULL)
		{
			number1 = p->getnum() + 1;
			input(number1);
		}
		else
		{
			while (p->getnext() != NULL)
				p = p->getnext();
			number2 = p->getnum() + 1;
			input(number2);
		}
	}
}
//输入飞机信息
void air::input(int number) {
	int atype = 0, anum = 0;
	float aoprice, adiscount, aaprice;
	char aname[20], adate[20], atime[20];
	airport *p;
	cout << "请输入航班号为" << endl;
	cin >> anum;
	cout << "请选择是：国内航班（输入1），国际航班（输入2）：" << endl;
	cin >> atype;
	cout << "请输入航班号为" << anum << "飞机信息" << endl;
	cout << "输入客户姓名:" << endl;
	cin >> aname;
	cout << "输入机票原价:" << endl;
	cin >> aoprice;
	cout << "输入折扣:(用小数表示)" << endl;
	cin >> adiscount;
	cout << "输入登机日期:" << endl;
	cin >> adate;
	cout << "输入登机时间:" << endl;
	cin >> atime;

	aaprice = 0;
	if (atype == 1) {
		p = new domestic(anum, aname, adate, atime, aoprice, adiscount, aaprice, atype);
	}
	else if (atype == 2) {
		p = new international(anum, aname, adate, atime, aoprice, adiscount, aaprice, atype);
	}
	cout << "下面计算工资:" << endl;
	p->input();
	p->calaprice();
	insert(p);
}
//新机票节点
void air::insert(airport *pnew) {
	airport *p = myfirst;
	if (p == NULL) {
		myfirst = pnew;
	}
	else {
		while (p->getnext() != NULL)
			p = p->getnext();
		p->setnext(pnew);
	}
}
//节点
void air::insert(int anum, char aname[], char adate[], char atime[], float aoprice, float adiscount, float aaprice, int atype) {
	airport *p = myfirst;
	if (p == NULL) {
		myfirst = new airport(anum, aname, adate, atime, aoprice, adiscount, aaprice, atype);
	}
	else {
		while (p->getnext() != NULL)
			p = p->getnext();
		p->setnext(new airport(anum, aname, adate, atime, aoprice, adiscount, aaprice, atype, p->getnext()));
	}
}
//按照航班号查询机票信息
bool air::findnum() {
	int id;
	airport *ahead = myfirst;
	airport *follow = ahead;
	cout << "飞机航班号:" << endl;
	cin >> id;
	if (ahead == NULL) {
		cout << "没有航班信息!" << endl;   return false;
	}
	else {
		while (ahead != NULL) {
			if (ahead->getnum() == id) {
				ahead->output();   return true;
			}
			else {
				follow = ahead;	 ahead = ahead->getnext();
			}
		}
		cout << "没有航班信息!" << endl;
		return false;
	}
}
//按照客户姓名查询机票信息
bool air::findname() {
	char tmpname[20];
	airport *ahead = myfirst;
	airport *follow = ahead;
	cout << "请输入员工的姓名:";
	cin >> tmpname;
	if (ahead == NULL) {
		cout << "没有航班信息!" << endl;  return false;
	}
	else {
		while (ahead != NULL) {
			if (strcmp(ahead->getname(), tmpname) == 0) {
				ahead->output();	  return true;
			}
			else {
				follow = ahead;    ahead = ahead->getnext();
			}
		}
		cout << "没有航班信息!" << endl;
		return false;
	}
}
//修改机票信息
bool air::modify() {
	int number;
	airport *ahead = myfirst;
	airport *follow = ahead;
	cout << "请输入要修改的飞机航班号编号:";
	cin >> number;
	if (ahead == NULL) {
		cout << "没有该飞机信息!" << endl;  return false;
	}
	else {
		while (ahead != NULL)
			if (ahead->getnum() == number) {
				ahead->output();
				while (1) {
					int i;
					float tmpnumber;
					char temp[30];
					cout << "请选择要修改的飞机信息:" << endl;
					cout << "   1:客户姓名  2:日期  3:原价   4:折扣  5:实际价格  6:时间 " << endl;
					cout << "   请选择(1~6)中的选项:";
					cin >> i;
					switch (i) {
					case 1: { cout << "输入修改客户姓名:";cin >> temp;strcpy(ahead->getname(), temp); }; break;
					case 2: { cout << "输入修改日期:"; cin >> temp;strcpy(ahead->getdate(), temp);   };break;
					case 3: { cout << "输入修改原价:";cin >> tmpnumber;ahead->getoprice();  };break;
					case 4: { cout << "输入修改折扣:";cin >> temp;ahead->getdiscount(); };break;
					case 5: { cout << "输入修改实际价格:";cin >> temp;ahead->getaprice();};break;
					case 6: { cout << "输入修改时间:";cin >> temp;strcpy(ahead->gettime(), temp);};break;
					}
					return true;
				}
			}
			else {
				ahead = ahead->getnext();  follow = ahead;
			}
	}
	cout << "没有航班信息!" << endl;
	return false;
}
//删除机票信息
bool air::deleteairport() {
	int i;
	airport *ahead = myfirst;
	airport *follow = ahead;
	cout << "请输入要删除飞机的航班号:";
	cin >> i;
	if (ahead == NULL) {
		cout << "没有飞机可以删除";
		return false;
	}
	else if (ahead->getnum() == i) {
		myfirst = myfirst->getnext();
		cout << "航班号为" << i << "的机票信息已被删除了!" << endl;
		delete ahead;
		return true;
	}
	else {
		ahead = ahead->getnext();
		while (ahead != NULL) {
			if (ahead->getnum() == i) {
				follow->setnext(ahead->getnext());
				cout << "航班号为" << i << "的机票信息已被删除" << endl;
				delete ahead;
				return true;
			}
			follow = ahead;
			ahead = ahead->getnext();
		}
		cout << "要删除的信息不存在,无法删除!" << endl;
		return false;
	}
}
//机票信息存盘
void air::save() {
	ofstream fout("airport.txt", ios::out);
	airport *p = myfirst;
	while (p) {
		fout << p->getnum() << "\t" << p->getname() << "\t" << p->getdate() << "\t" << p->gettime() << "\t" << p->getoprice() << "\t" << p->getdiscount() << "\t" << p->getaprice() << "\t" << p->gettype() << endl;
		p = p->getnext();
	}
	fout.close();
	cout << "保存数据已经完成" << endl;
}
//显示所有机票信息
void  air::showall() {
	airport *ahead = myfirst;
	cout << setw(4) << "航班号" << setw(10) << "客户姓名" << setw(13) << "出发日期" << setw(13) << "出发时间" << setw(10) << "原来价格" << setw(6) << "折扣" << setw(10) << "实际价格" << setw(10) << "飞机类型" << endl;
	while (ahead != NULL) {
		cout << setw(4) << ahead->getnum() << setw(11) << ahead->getname() << setw(17) << ahead->getdate()
			<< setw(8) << ahead->gettime() << setw(10) << ahead->getoprice() << setw(8) << ahead->getdiscount()
			<< setw(8) << ahead->getaprice() << setw(8) << ahead->gettype() << endl;
		ahead = ahead->getnext();
	}
}