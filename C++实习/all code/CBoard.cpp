#include "CBoard.h"
#include <iostream>
#include <windows.h> //包含了与控制台相关操作有关的函数（gotoxy函数）
#include<cstdlib>//包含随机函数srand，rand
#include<ctime>//包含time()函数
#include<conio.h>//包含_getch()和_kbhit()判断键盘输入，有则返回非零值
#include "CTetromino.h"
using namespace std;
CBoard::CBoard(){}
void CBoard::color(int c)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
    //SetConsoleTextAttribute是设置控制台窗口字体颜色和背景颜色的函数
 }

void CBoard::gotoxy(short int x,short int y)
{
    COORD pos = {x,y};
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);// 获取标准输出设备句柄
    SetConsoleCursorPosition(hOut, pos);//两个参数分别是指定哪个窗体，具体位置
}

void CBoard::DrawMap()//一个方块占一个位置，手动乘2
{
    cin >> static_level;//输入初始难度
    gotoxy(0, 0);
    cout << "████████████████████████████████████████████████████████████████████" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ██           "; color(0x0A); cout << "下一个图形"; color(0x07); cout << "       ██" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ████████████████████████████████" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ██     ↑ — 旋转               ██" << endl;
    cout << "██                                  ██     ↓ — 加速下移           ██" << endl;
    cout << "██                                  ██     ← — 左移               ██" << endl;
    cout << "██                                  ██     → — 右移               ██" << endl;
    cout << "██                                  ██     空格 — 暂停            ██" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ██     得分：                 ██" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ██     难度等级："; color(0x0c); cout << static_level; color(0x07); cout << "            ██" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "██                                  ██                            ██" << endl;
    cout << "████████████████████████████████████████████████████████████████████" << endl;

}

void CBoard::Welcome()
{
    color(0x01);
    cout << "██████████████████████████████████" << endl;
    cout << "██                              ██" << endl;
    cout << "██";
    color(0x0F);
    cout << "          俄罗斯方块";
    color(0x01);
    cout << "          ██" << endl;
    cout << "██                              ██" << endl;
    cout << "██████████████████████████████████" << endl;
    cout << "██                              ██" << endl;
    cout << "██";
    color(0x0f);
    cout << "          操作方式";
    color(0x01);
    cout << "            ██" << endl;
    cout << "██";
    color(0x0f);
    cout << "          ↑-旋转";
    color(0x01);
    cout << "              ██" << endl;
    cout << "██";
    color(0x0f);
    cout << "          ↓-加速下移";
    color(0x09);
    cout << "          ██" << endl;
    cout << "██";
    color(0x0f);
    cout << "          →-右移";
    color(0x09);
    cout << "              ██" << endl;
    cout << "██";
    color(0x0f);
    cout << "          ←-左移";
    color(0x09);
    cout << "              ██" << endl;
    cout << "██                              ██" << endl;
    cout << "██████████████████████████████████" << endl;
    cout << "██                              ██" << endl;
    cout << "██        ";
    color(0x0E);
    cout << "按1-3键选择难度";
    color(0x09);
    cout << "       ██" << endl;
    cout << "██                              ██" << endl;
    cout << "██████████████████████████████████" << endl;
    color(0x07);
    DrawMap();
}

void CBoard ::Draw(int x, int y , int num)//绘制俄罗斯方块图形
{
    int nx, ny;
    for (int i = 0; i < 4; i++)
    {
        nx = x + shape[num][2 * i+1];
        ny = y + shape[num][2 * i ];
        gotoxy((nx + 1)*2, ny + 1);//由于绘制俄罗斯方块时，每个方块需要占用两个字符的位置，因此需要将x坐标乘以2
        color(i + 10);
        cout << "██";

    }
    color(0x07);
}

int CBoard::Down()            //自动下落
{
    for(int next=0; point[1]<26;)
    {
        level=static_level;
        if(_kbhit())
            GetKey();
        if(_kbhit())
            GetKey();
        if(_kbhit())
            GetKey();            //提高左右移动灵敏性（待探索更优策略）
        if(Judge(7,0,num)==0)    //无法入画，游戏结束，调用结束画面函数
        {
           gotoxy(16,13);
           color(0x0E);cout<<"游戏结束!";
           gotoxy(14,14);
           cout<<"您的得分为：";
           color(0x0C);
           cout<<score;color(7);
           gotoxy(0,29);
           return 0;
        }
        else if(Judge_fixed())             //判断下一位置是否有效，固定方块
        {
            point[0]=7;
            point[1]=0;                    //固定后更新下一出现方块初始位置
            cin.sync();                   //清空键盘缓冲区，避免玩游戏着急所导致的延迟问题
            break;
        }//有效
        else                              //继续下落（速度设置待探索
        {
            Clear(point[0],point[1],num);
            point[1]=next++;
            Draw(point[0],point[1],num);
            Sleep(ChooseLevel());//等待x毫秒

        }
        level=static_level;  //松开下键，将速度调回原来
    }
    return 1;
}

void CBoard::GetKey()//按下键调用该函数
{
    int key ,key2;
    key=_getch();
    //读取方向键时，需要调用两次，第一次调用返回0或0xEO
    if(key==224 ||key==0)
    {
        key2=_getch();//第二次调用返回实际的键值
        if(key2==72)//上
        {
            int temp;
            temp=num;
            Turn();
            if(Judge(point[0],point[1],num)!=0)
            {
                Clear(point[0],point[1],temp);
                Draw(point[0],point[1],num);
            }
            else num=temp;
        }
        if(key2==80)//下
        {
            level=static_level+2;//利用chooselevel直接修改到最高速度，实现快速下降
        }
        if(key2==75)
        {
            if(Judge(point[0]-1,point[1],num)!=0)//左，先检测再移动
          {
            Clear(point[0],point[1],num);
            point[0]--;
            Draw(point[0],point[1],num);
          }
        }

        if(key2==77)//右
        {
            if(Judge(point[0]+1,point[1],num)!=0)
            {
                Clear(point[0],point[1],num);
                point[0]++;
                Draw(point[0],point[1],num);
            }

        }

     }
     if(key==32)
     {
         Pause();
     }
}

void CBoard::Clear(int x, int y , int num)//清除画出的图形，为绘制下一个图形做准备
{
    int nx, ny;
    for (int i = 0; i < 4; i++)
    {
        nx = x + shape[num][2 * i+1];
        ny = y + shape[num][2 * i ];
        gotoxy((nx + 1)*2, ny + 1);
        cout << "  ";
    }
}

void CBoard::Turn()//顺时针旋转图形
{
    switch(num)
    {
    case 0://丨型一型的旋转
        num=1;
        break;
    case 1:
        num=0;
        break;
    case 2://田型不变
        num=2;
        break;
    case 3://四种L型的旋转
        num=4;
        break;
    case 4:
        num=5;
        break;
    case 5:
        num=6;
        break;
    case 6:
        num=3;
        break;
    case 7://反L型的四种变换
        num=8;
        break;
    case 8:
        num=9;
        break;
    case 9:
        num=10;
        break;
    case 10:
        num=7;
        break;
    case 11://闪电型的旋转
        num=12;
        break;
    case 12:
        num=11;
        break;
    case 13://另一种闪电型的旋转
        num=14;
        break;
    case 14:
        num=13;
        break;
    case 15://山型的旋转
        num=16;
        break;
    case 16:
        num=17;
        break;
    case 17:
        num=18;
        break;
    case 18:
        num=15;
        break;
    }
}

void CBoard::Pause()//游戏暂停,方块停止下落，输出文字游戏暂停，输出得分情况，再次摁下暂停键，游戏继续
{
    gotoxy(16,13);
    color(0x0e);
    cout<<"游戏暂停!";
    gotoxy(14,14);
    cout<<"您的得分为：";
    color(0x0c);
    cout<<score;color(7);
    gotoxy(0,29);
    while(1)
    {
        int key;
        key=_getch();
        if(key==32)
        {
            gotoxy(16,13);
            cout<<"            ";
            gotoxy(14,14);
            cout<<"                    ";
            for(int j=12;j<=13;j++)
            {
                for(int i=6;i<12;i++)
                {
                     if(map[i][j]==1)
                     {
                          gotoxy((i+1)*2,j+1);
                          cout<<"■";
                     }
                }
            }
            Draw(point[0],point[1],num);
            break;
        }
    }
}

bool CBoard::Judge(int x,int y,int num)  //碰撞检测、出界（上下左右）检测
{
       int x1,y1;
       for(int i=0;i<4;i++)
       {
              x1=x+shape[num][i*2+1];
              y1=y+shape[num][i*2];
              if(!(x1 <= 16 && x1 >= 0 && y1 < 26&& y1 >= 0 && !map[x1][y1]))
                     {
                            return false;//
                     }
       }
       return true; //
}

bool CBoard::Judge_fixed()  //判断能否固定
{
    if(!(Judge(point[0],point[1]+1,num)))//下一位置无效，方块停止，更新画面，重新生成初始块
    {
        int nx, ny;
        for (int i = 0; i < 4; i++)
        {
            nx = point[0] + shape[num][2 * i+1];
            ny = point[1] + shape[num][2 * i ];
            gotoxy((nx + 1)*2, ny + 1);//由于绘制俄罗斯方块时，每个方块需要占用两个字符的位置，因此需要将x坐标乘以2
            color(7);
            cout << "██";
        }
        for (int i = 0; i < 4; i++)
        {
            nx = point[0] + shape[num][2 * i+1];
            ny = point[1] + shape[num][2 * i ];
            map[nx][ny]=1;
        }

        return true;
    }
        return false;
}

int CBoard::ChooseLevel()              //选择难度
{
       int wait;
       switch(level)
       {
       case(1):
              wait=400;
              break;
       case(2):
              wait=300;
              break;
       case(3):
              wait=100;
              break;
       case(4):
              wait=50;
              break;
       case(5):
              wait=20;
              break;
       }
       return wait;
}

void CBoard::Updata()//更新界面，消除一整行，并把上面的都挪到下面来
{
    int all;
    for(int j=0;j<26;j++)
    {
        all=0;
        for(int i=0;i<17;i++)
        {
            all=all+map[i][j];
        }
        if(all==17)
        {
            score+=10;
            gotoxy(52,21);
            color(4);
            cout<<score;
            color(7);//更新分数
            gotoxy(2,j+1);
            cout<<"                                  ";
            for(int i=0;i<17;i++)//把已经消除的方块修改成0
            {
                map[i][j]=0;
            }
            for(int x=j;x>0;x--)
                {
                    for(int i=0;i<17;i++)
                    {
                        if(map[i][x]==1)
                        {
                            map[i][x]=0;
                            map[i][x+1]=1;
                            gotoxy(2*(i+1),x+1);
                            cout<<"  ";
                            gotoxy(2*(i+1),x+2);
                            cout<<"██";
                            }
                    }
                }
        }
    }
}

void CBoard::Run()
{
    srand((unsigned int)time(NULL));//调用随机函数：在rand调用之前设置srand，
                                    //               若不设置当rand调用时随机数种子默认为1，
                                    //               则每次随机的数也一样
                                    //               (unsigned int)time(NULL)给一个持续变化的量
    Welcome();
    gotoxy(52,21);
    color(0x0C);cout<<score;color(0x0c);//初始分数输出
    while(1)
    {
        Updata();  //更新画面
        next_num=rand()%19;//rand会返回一个0-18之间的伪随机数
        Draw(24,5,next_num);          //画下一图形
        if(Down()==0)
            break;
        num=next_num;
        Clear(24,5,num);              //清除下一图形
    }
}

