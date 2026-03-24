#include "CTetromino.h"
#include <iostream>
#include <windows.h> //包含了与控制台相关操作有关的函数（gotoxy函数）
#include<cstdlib>//包含随机函数srand，rand
#include<ctime>//包含time()函数
#include<conio.h>//包含_getch()和_kbhit()判断键盘输入，有则返回非零值
using namespace std;
CTetromino::CTetromino()             //初始化
{
        int i, j;
        for (i = 0; i < 17; i++)
        {
            for (j = 0; j < 28; j++)
            {
                map[i][j] = 0;
            }
        }
        point[0] = 7;
        point[1] = 0;
        score = 0;
        num= rand()%19;                     //随机规定初始图形号



}
