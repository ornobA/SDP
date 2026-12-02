#include "FEHLCD.h"
#include "FEHImages.h"
#include "FEHKeyboard.h"
// Name of project
// Written by Ornob Amin and Yash Patel
#define PLAYER_RADIUS 5
#define TABLE_BOUNDS {50, 270, 66, 174, 160} // Formatted minX, maxX, maxY, maxY, middleX
// Image declarations
FEHImage bg1("backgroundEasy.png"), bg2("backgroundMed.png"), bg3("backgroundHard.png");
FEHImage table1("onePlayerTable.png"), table2("twoPlayerTable.png");
// Class definitions
class Player
{
public:
    int x;
    int y;
    bool moving;
    int score;
    float direction;
    int speed = 5;
    int playerNum;
    int controlMode;
    Player(int number, int mode)
    {
        if (number == 1) // player 1
        {
            x = 104;
            y = 120;
            playerNum = number;
            controlMode = 1; // Temporarily hard coded to use WASD
        }
        else if (number == 2) // player 2
        {
            x = 216;
            y = 120;
            playerNum = number;
            controlMode = 2; // Temporarily hard coded to use arrow keys
        }
        else
        {
            x = 0;
            y = 0;
        }
    }
};

class Puck
{
public:
    int x;
    int y;
    float direction;
    int speed;
    int r = 5;
    Puck(int mode)
    {
        x = 160;
        y = 120;
        speed = 5;
    }
};
// Function prototypes
void introScreen();
void renderStep(Player, Player);
void inputCheck(Player &);
bool checkBounds(Player &);

int main()
{
    // Load intro screen
    introScreen();
    // Clear background
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    bg1.Draw(0, 0);
    table2.Draw(0, 0);
    Player p1(1, 0), p2(2, 0);

    renderStep(p1, p2);

    while (1)
    {
        inputCheck(p1);
        inputCheck(p2);
        renderStep(p1, p2);
        LCD.Update();
        // Never end
        Sleep(10);
    }
    return 0;
}

void introScreen()
{
}
void renderStep(Player p1, Player p2)
{
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    bg1.Draw(0, 0);
    table2.Draw(0, 0);
    // LCD.WriteLine(p.x);
    // LCD.WriteLine(p.y);
    //p1
    LCD.SetFontColor(0xc0e2ed);
    LCD.DrawCircle(p1.x, p1.y, PLAYER_RADIUS);
    LCD.SetFontColor(0x5d8c9c);
    LCD.FillCircle(p1.x, p1.y, PLAYER_RADIUS);
    //p2
    LCD.SetFontColor(0xedc0cb);
    LCD.DrawCircle(p2.x, p2.y, PLAYER_RADIUS);
    LCD.SetFontColor(0x9c5d7d);
    LCD.FillCircle(p2.x, p2.y, PLAYER_RADIUS);
}
void inputCheck(Player &p)
{
    if (p.controlMode == 1)
    {
        if (Keyboard.isPressed(KEY_D))
        {
            p.x += p.speed;
        }
        if (Keyboard.isPressed(KEY_W))
        {
            p.y -= p.speed;
        }
        if (Keyboard.isPressed(KEY_A))
        {
            p.x -= p.speed;
        }
        if (Keyboard.isPressed(KEY_S))
        {
            p.y += p.speed;
        }
        if (Keyboard.isPressed(KEY_W) || Keyboard.isPressed(KEY_A) || Keyboard.isPressed(KEY_S) || Keyboard.isPressed(KEY_D))
        {
            p.moving = true;
        }
        else
        {
            p.moving = false;
        }
    }
    else if (p.controlMode == 2)
    {
        if (Keyboard.isPressed(KEY_LEFT))
        {
            p.x -= p.speed;
        }
        if (Keyboard.isPressed(KEY_UP))
        {
            p.y -= p.speed;
        }
        if (Keyboard.isPressed(KEY_RIGHT))
        {
            p.x += p.speed;
        }
        if (Keyboard.isPressed(KEY_DOWN))
        {
            p.y += p.speed;
        }
    }
}
bool checkBounds(Player &p){
    if (p.y > 174)
        {
            p.y = 174;
        }
        else if (p.y < 66)
        {
            p.x = 66;
        }
    if (p.playerNum = 1){
        if (p.x > 160)
        {
            p.x = 160;
        }
        else if (p.x < 50){
            p.x = 50;
        }
    }
}