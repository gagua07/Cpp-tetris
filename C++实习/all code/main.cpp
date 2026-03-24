#include <iostream>
#include <windows.h> //包含了与控制台相关操作有关的函数（gotoxy函数）
#include<cstdlib>//包含随机函数srand，rand
#include<ctime>//包含time()函数
#include<conio.h>//包含_getch()和_kbhit()判断键盘输入，有则返回非零值
#include "CTetromino.h"
#include "CBoard.h"


using namespace std;

int main()
{
    CBoard g;
    g.Run();
    return 0;
}
