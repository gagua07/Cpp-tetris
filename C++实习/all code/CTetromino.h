#ifndef CTETROMINO_H
#define CTETROMINO_H

#include <iostream>
#include <windows.h> //包含了与控制台相关操作有关的函数（gotoxy函数）
#include<cstdlib>//包含随机函数srand，rand
#include<ctime>//包含time()函数
#include<conio.h>//包含_getch()和_kbhit()判断键盘输入，有则返回非零值

using namespace std;

class CTetromino
{
protected:
    int map[17][28];         //地图大小
    int level;               //游戏难度等级
    int static_level;        //标记的初始速等级（速度
    int score;               // 得分
    int point[2];            //初始点，所有图形都是以此为基准绘制的
    int num;                 //图形号
    int next_num;            //下一图形号
    const int shape[19][8] =                    //组成图形的各个点的各个坐标，先纵后横
{
       {0,0,1,0,2,0,3,0},{0,1,0,2,0,0,0,3},                                    //丨型和一型
       {0,1,0,0,1,0,1,1},                                                      //田型
       {0,0,1,0,1,1,1,2},{0,0,0,1,1,0,2,0},{1,2,0,0,0,1,0,2},{0,1,1,1,2,0,2,1},//L型的四种
       {1,1,1,0,1,2,0,2},{0,0,2,1,1,0,2,0},{1,0,0,0,0,1,0,2},{0,1,1,1,0,0,2,1},//反L型的四种
       {0,0,0,1,1,1,1,2},{0,1,1,0,1,1,2,0},                                    //闪电型
       {0,1,0,2,1,0,1,1},{0,0,1,0,1,1,2,1},                                    //另一种闪电型
       {0,1,1,0,1,1,1,2},{0,0,1,0,1,1,2,0},{0,0,0,1,0,2,1,1},{0,1,1,1,2,1,1,0} //山型的四种
};
public:
    CTetromino();             //初始化
};

#endif // CTETROMINO_H
