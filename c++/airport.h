// airport.h: interface for the airport class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_AIRPORT_H__5D7F435F_14FE_4BDA_A3A4_787A59A4D61A__INCLUDED_)
#define AFX_AIRPORT_H__5D7F435F_14FE_4BDA_A3A4_787A59A4D61A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include<iostream>
#include<string>
#include<fstream>//包含文件流对象文件
#include<iomanip>
using namespace std;
class airport {//定义飞机
protected:
	int     num;//航班号 
	char    name[20];//客户姓名
	char    date[20];//日期
	char    time[20];//时间
	float   oprice;//原价
	float   discount;//折扣
	float   aprice;//实际价格
	int		type;//飞机类型 
	airport *mynext;//指向下一个飞机的指针 
public:
	airport();
	airport(int anum, char aname[], char adate[], char atime[], float aoprice, float adiscout, float aaprice, int atype);
	airport(int anum, char aname[], char adate[], char atime[], float aoprice, float adiscout, float aaprice, int atype, airport *next);//有参函数构造的定义
	int      getnum();//提取航班号
	char    *getname();//提取姓名
	char    *getdate();//提取日期
	char    *gettime();//提取时间
	float    getoprice();//提取机票原价
	float    getdiscount();//提取折扣
	float    getaprice();//提取实际工资
	virtual void     calaprice();//计算实际价格
	void	 setprice(float a);//设置机票价格
	int		 gettype();//提取飞机类型
	airport *getnext();//提取指向下一个飞机的指针
	void	 setnext(airport *next);//设置指向下一个飞机指针的函数
	void	 output();//输出飞机信息
	virtual	void	 input();
};

class domestic :virtual public airport {
public:
	domestic();//国内无参函数构造
	domestic(int anum, char aname[], char adate[], char atime[], float aoprice, float adiscout, float aaprice, int atype);
	
	void	calaprice();//计算国内航班的实际价格
	void	input();//
private:
	float	jianshe;//机场建设费
	float	ranyou;//燃油附加费 
};

class international :virtual public airport {
public:
	international();//国际无参函数构造 
	international(int anum, char aname[], char adate[], char atime[], float aoprice, float adiscout, float aaprice, int atype);
	
	void	calaprice();//计算国际航班实际价格 
	void	input();
private:
	float	shuifei;//税费 
};

#endif // !defined(AFX_AIRPORT_H__5D7F435F_14FE_4BDA_A3A4_787A59A4D61A__INCLUDED_)
