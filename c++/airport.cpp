// airport.cpp: implementation of the airport class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "airport.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

airport::airport() {//飞机类无参构造函数
	num = 0;
	strcpy(name, "");
	strcpy(date, "");
	strcpy(time, "");
	oprice = 0.0;
	discount = 0.0;
	aprice = 0.0;
	type = 0;
	mynext = NULL;
}
airport::airport(int anum, char aname[], char adate[], char atime[], float aoprice, float adiscount, float aaprice, int atype) {//飞机类有参构造函数
	num = anum;
	strcpy(name, aname);
	strcpy(date, adate);
	strcpy(time, atime);
	oprice = aoprice;
	discount = adiscount;
	aprice = aaprice;
	type = atype;
	mynext = NULL;
};
airport::airport(int anum, char aname[], char adate[], char atime[], float aoprice, float adiscount, float aaprice, int atype, airport *next) {//飞机类有参函数构造
	num = anum;
	strcpy(name, aname);
	strcpy(date, adate);
	strcpy(time, atime);
	oprice = aoprice;
	discount = adiscount;
	aprice = aaprice;
	type = atype;
	mynext = NULL;
};
//函数实现
int   airport::getnum() { return num; }
char *airport::getname() { return name; }
char *airport::getdate() { return date; }
char *airport::gettime() { return time; }
float airport::getoprice() { return oprice; }
float airport::getdiscount() { return discount; }
float airport::getaprice() { return aprice; }
void  airport::calaprice() {}
void  airport::setprice(float a) { oprice = a; }
int   airport::gettype() { return type; }
airport *airport::getnext() { return mynext; }
void  airport::setnext(airport *next) { mynext = next; }
void  airport::input() {}
void  airport::output() {
	cout << "航班号:" << num << endl;
	cout << "客户姓名:" << name << endl;
	cout << "出发日期:" << date << endl;
	cout << "出发时间:" << time << endl;
	cout << "机票原价:" << oprice << endl;
	cout << "实际价格:" << aprice << endl;
	cout << "折扣:" << discount << endl;
	cout << "飞机类型:" << type << endl;
}
//国内航班的实现
domestic::domestic() {
	jianshe = 50;
	ranyou = 70;
}

domestic::domestic(int anum, char aname[], char adate[], char atime[], float aoprice, float adiscount, float aaprice, int atype) :airport(anum, aname, adate, atime, aoprice, adiscount, aaprice, atype) {
	jianshe = 50;
	ranyou = 70;
}
void domestic::input() {
	cout << "输入机场建设费:";
	cin >> jianshe;
	cout << "输入燃油费:";
	cin >> ranyou;
}
void domestic::calaprice() {
	aprice = oprice*discount + jianshe + ranyou;
}
//国际航班的实现
international::international() {
	shuifei = 100;
}

international::international(int anum, char aname[], char adate[], char atime[], float aoprice, float adiscount, float aaprice, int atype) :airport(anum, aname, adate, atime, aoprice, adiscount, aaprice, atype) {
	shuifei = 100;
}

void international::input() {
	cout << "输入税费";
	cin >> shuifei;
}

void international::calaprice() {
	aprice = oprice*discount + shuifei;
}