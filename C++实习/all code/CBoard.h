#ifndef CBOARD_H
#define CBOARD_H
#include "CTetromino.h"

class CBoard :public CTetromino
{
    public:
    CBoard() ;
//    int A;
    void color(int);              //设置颜色√
    void Welcome();               //欢迎界面√
    void DrawMap();               //画总界面√
    int ChooseLevel();            //选择难度√
    void Draw(int, int, int);    //画图形√
    void Clear(int, int, int);   //清除图形√
    void Turn();                  //方块旋转√
    bool Judge(int, int, int);   //判断是否可画√
    bool Judge_fixed();            //判断能否固定√
    int Down();                  //判断出界，能否下落√
    void GetKey();                //键盘输入√
    void Updata();                //更新界面 （消除整行，画面方块整体下移；转变降落方块的颜色；更新分数）
    void Run();                   //运行游戏
    void Pause();                 //游戏暂停√
    void gotoxy(short int ,short int );
};

#endif // CBOARD_H
