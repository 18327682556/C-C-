// air.h: interface for the air class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_AIR_H__47D2D456_1A76_4D83_ADD5_6363281C4213__INCLUDED_)
#define AFX_AIR_H__47D2D456_1A76_4D83_ADD5_6363281C4213__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "airport.h"
class air {
private:
	airport *myfirst;//指向飞机的指针
public:
	air();//无参函数
	air(int anum, char aname[], char adate[], char atime[], float aoprice, float adiscout, float aaprice, int atype);//有参函数的构建
	~air();//air类析构函数
	void load();//加载
	void add();//增加飞机信息
	void input(int number);//输入新机票信息
	void insert(int anum, char aname[], char adate[], char atime[], float aoprice, float adiscout, float aaprice, int atype);//节点
	void insert(airport *);//新机票节点
	bool findnum();//按照航班号查询机票信息
	bool findname();//按照姓名查询机票信息
	bool modify();//修改机票信息
	bool deleteairport();//删除机票信息
	void save();//机票信息存盘
	void showall();//显示所有机票信息
};


#endif // !defined(AFX_AIR_H__47D2D456_1A76_4D83_ADD5_6363281C4213__INCLUDED_)
