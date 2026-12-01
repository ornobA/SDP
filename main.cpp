#include "FEHLCD.h"
#include "FEHImages.h"
#include "FEHKeyboard.h"
// Name of project
// Written by Ornob Amin and Yash Patel

//Image declarations
FEHImage bg1("backgroundEasy.png"), bg2("backgroundMed.png"), bg3("backgroundHard.png");
FEHImage table1("onePlayerTable.png"), table2("twoPlayerTable.png");
// Class definitions
class Player{
    public:
        int x;
        int y;
        int r = 5;
        bool moving;
        int score;
        float direction;
        int speed = 5;
        Player(int number){
            if (number == 1) //player 1
            {
                x = 104;
                y = 120;
            }
            else if (number == 2) //player 2
            {
                x = 116;
                y = 120;   
            }
            else{
                x = 0;
                y = 0;
            }
        }
};

class Puck{
    public:
        int x;
        int y;
        float direction;
        int speed;
        int r = 5;
        Puck(){
            x = 160;
            y = 120;
            speed = 5;
        }
};
// Function prototypes
void introScreen();
void renderStep(Player, int);
void inputCheck(Player);

int main()
{
    bg1.Drwa()
    // Clear background
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();

    Player p1(1), p2(2);
    
    
    renderStep(p1, p1.r);

    while (1)
    {
        inputCheck(p1);
        renderStep(p1, r);
        LCD.Update();
        // Never end
        Sleep(10);
    }
    return 0;
}

void introScreen()
{
}
void renderStep(Player p, int r)
{
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    LCD.SetFontColor(0xc0e2ed);
    LCD.DrawCircle(p.x, p.y, r);
    LCD.SetFontColor(0x5d8c9c);
    LCD.FillCircle(p.x, p.y, r);
}
void inputCheck(Player p)
{
    if (Keyboard.isPressed(KEY_D))
        {
            p.x += p.speed;
        }
    if (Keyboard.isPressed(KEY_W))
        {
            p.y += p.speed;
        }
    if (Keyboard.isPressed(KEY_A))
        {
            p.x -= p.speed;
        }
    if (Keyboard.isPressed(KEY_S))
        {
            p.y -= p.speed;
        }
    if(Keyboard.isPressed(KEY_W) || Keyboard.isPressed(KEY_A) || Keyboard.isPressed(KEY_S) || Keyboard.isPressed(KEY_D))
        {
            p.moving = true;
        }
    else 
        {
            p.moving = false;
        }
}