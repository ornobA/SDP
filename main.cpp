#include <FEHLCD.h>
#include <FEHImages.h>
#include <FEHKeyboard.h>
#include <cmath>
#include <stdio.h>

// Name of project
// Written by Ornob Amin and Yash Patel

#define FRAME_TIME 15 // Duration of 1 frame in ms
#define PLAYER_RADIUS 5
// #define TABLE_BOUNDS {50, 270, 66, 174, 160} // Formatted minX, maxX, maxY, maxY, middleX

// Image declarations
FEHImage bg1("backgroundEasy.png"), bg2("backgroundMed.png"), bg3("backgroundHard.png");
FEHImage table1("onePlayerTable.png"), table2("twoPlayerTable.png");
// Class prototypes
class Player;
class Puck;
// Function prototypes
void introScreenLoop();
void initializeScreen();

int introScreen();
void controlsScreen();
void statisticsScreen();
void creditsScreen();

void newRound();
void renderStep(Player, Player, Puck);
void inputCheck(Player &);
bool checkPlayerBounds(Player &);
void collisionCheck(Player &, Player &, Puck &);
void checkPuckBounds(Puck &);
bool goalCheck(Player &, Player &, Puck &);

void updatePuck(Puck &);
// Class definitions
class Player
{
public:
    int x;
    int y;
    bool moving;
    int score = 0;
    float direction;
    int speed = 4;
    int playerNum;
    int controlMode;
    int color1;
    int color2;
    Player(int number, int mode)
    {
        if (number == 1) // player 1
        {
            x = 104;
            y = 120;
            playerNum = number;
            controlMode = 1; // Temporarily hard coded to use WASD
            color1 = 0xc0e2ed;
            color2 = 0x5d8c9c;
        }
        else if (number == 2) // player 2
        {
            x = 216;
            y = 120;
            playerNum = number;
            controlMode = 2; // Temporarily hard coded to use arrow keys
            color1 = 0xedc0cb;
            color2 = 0x9c5d7d;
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
    int color1 = 0x292929;
    int color2 = 0x636363;
    int lastHit = -1;
    float velocity[2] = {0, 0}; // {Vx, Vy}
    Puck(int mode)
    {
        x = 160;
        y = 120;
        speed = 5;
    }
};

int main()
{
    introScreenLoop();
    newRound();
}
void newRound()
{
    // Clear background
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    bg1.Draw(0, 0);
    table2.Draw(0, 0);
    Player p1(1, 0), p2(2, 0);
    Puck pk(0);
    renderStep(p1, p2, pk);
    while (1)
    {
        inputCheck(p1);
        inputCheck(p2);
        checkPlayerBounds(p1);
        checkPlayerBounds(p2);
        collisionCheck(p1, p2, pk);
        checkPuckBounds(pk);
        updatePuck(pk);
        renderStep(p1, p2, pk);
        if (goalCheck(p1, p2, pk))
        {
            LCD.Update();
            Sleep(1200);
            newRound();
        }
        LCD.Update();
        // Never end
        Sleep(FRAME_TIME);
    }
}

void introScreenLoop()
{
    // Variables
    bool ready = false;
    // Load intro screen

    while (ready == false)
    {
        int menuToOpen = introScreen();
        if (menuToOpen == 1)
        {
            ready = true;
        }
        else if (menuToOpen == 2)
        {
            controlsScreen();
        }
        else if (menuToOpen == 3)
        {
            statisticsScreen();
        }
        else if (menuToOpen == 4)
        {
            creditsScreen();
        }
    }
}

int introScreen()
{
    // Visual setup
    LCD.Clear();
    bg1.Draw(0, 0);
    LCD.SetFontColor(0xc7db76);
    LCD.SetFontScale(1.2);
    LCD.WriteAt("Fun Electronic Hockey", 15, 30);
    LCD.SetFontScale(0.8);
    // 320 by 240
    LCD.DrawRectangle(30, 70, 120, 60);
    LCD.WriteAt("Play", 40, 80);
    LCD.DrawRectangle(170, 70, 120, 60);
    LCD.WriteAt("Controls", 180, 80);
    LCD.DrawRectangle(30, 150, 120, 60);
    LCD.WriteAt("Statistics", 40, 160);
    LCD.DrawRectangle(170, 150, 120, 60);
    LCD.WriteAt("Credits", 180, 160);
    // Player interaction
    int touchX, touchY;
    while (LCD.Touch(&touchX, &touchY))
    {
    }
    while (!LCD.Touch(&touchX, &touchY))
    {
    }
    if (touchX > 30 && touchX < 150 && touchY > 70 && touchY < 130)
    {
        return 1;
    }
    else if (touchX > 170 && touchX < 290 && touchY > 70 && touchY < 130)
    {
        return 2;
    }
    else if (touchX > 30 && touchX < 150 && touchY > 150 && touchY < 210)
    {
        return 3;
    }
    else if (touchX > 170 && touchX < 290 && touchY > 150 && touchY < 210)
    {
        return 4;
    }
    else
    {
        // test
        return 1;
    }
}
void controlsScreen()
{
    // Visual setup
    LCD.Clear();
    bg2.Draw(0, 0);
    LCD.SetFontColor(0xc7db76);
    LCD.SetFontScale(1.2);
    LCD.WriteAt("Controls", 15, 30);
    LCD.SetFontScale(0.8);
    LCD.WriteAt("The goal of the game is to", 15, 55);
    LCD.WriteAt("score 5 points by pushing the", 15, 70);
    LCD.WriteAt("puck into the opponent's goal.", 15, 85);
    LCD.WriteAt("Player 1: Use WASD to move mallet.", 15, 120);
    LCD.WriteAt("Player 2: Use Arrow Keys to move", 15, 140);
    LCD.WriteAt("mallet.", 15, 160);
    LCD.SetFontScale(1);
    LCD.WriteAt("Touch screen to exit.", 15, 180);
    // Player interaction
    int touchX, touchY;
    while (LCD.Touch(&touchX, &touchY))
    {
    }
    while (!LCD.Touch(&touchX, &touchY))
    {
    }
    introScreen();
}
void statisticsScreen()
{
    // Visual setup
    LCD.Clear();
    bg3.Draw(0, 0);
    LCD.SetFontColor(0xc7db76);
    LCD.SetFontScale(1.2);
    LCD.WriteAt("Statistics", 15, 30);
    LCD.SetFontScale(0.8);
    int games1 = 5;
    int games2 = 24;

    LCD.WriteAt("Player 1 has won ", 15, 60);
    LCD.WriteAt(games1, 170, 60);
    LCD.WriteAt(" games", 200, 60);

    LCD.WriteAt("Player 2 has won", 15, 75);
    LCD.WriteAt(games2, 170, 75);
    LCD.WriteAt(" games", 200, 75);

    LCD.SetFontScale(1);
    LCD.WriteAt("Touch screen to exit.", 15, 180);
    // Player interaction
    int touchX, touchY;
    while (LCD.Touch(&touchX, &touchY))
    {
    }
    while (!LCD.Touch(&touchX, &touchY))
    {
    }
    introScreen();
}
void creditsScreen()
{
    // Visual setup
    LCD.Clear();
    bg3.Draw(0, 0);
    LCD.SetFontColor(0xc7db76);
    LCD.SetFontScale(1.2);
    LCD.WriteAt("Credits", 15, 30);
    LCD.SetFontScale(0.8);
    LCD.WriteAt("Fun Electronic Hockey was", 15, 65);
    LCD.WriteAt("developed by Yash Patel", 15, 80);
    LCD.WriteAt("and Ornob Amin.", 15, 95);
    LCD.SetFontScale(1);
    LCD.WriteAt("Touch screen to exit.", 15, 180);
    // Player interaction
    int touchX, touchY;
    while (LCD.Touch(&touchX, &touchY))
    {
    }
    while (!LCD.Touch(&touchX, &touchY))
    {
    }
    introScreen();
}

void renderStep(Player p1, Player p2, Puck pk)
{
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    bg1.Draw(0, 0);
    table2.Draw(0, 0);
    // Player 1 Draw
    LCD.SetFontColor(p1.color1);
    LCD.DrawCircle(p1.x, p1.y, PLAYER_RADIUS);
    LCD.SetFontColor(p1.color2);
    LCD.FillCircle(p1.x, p1.y, PLAYER_RADIUS);
    // Player 2 Draw
    LCD.SetFontColor(p2.color1);
    LCD.DrawCircle(p2.x, p2.y, PLAYER_RADIUS);
    LCD.SetFontColor(p2.color2);
    LCD.FillCircle(p2.x, p2.y, PLAYER_RADIUS);
    // Puck Draw
    LCD.SetFontColor(pk.color1);
    LCD.DrawCircle(pk.x, pk.y, PLAYER_RADIUS);
    LCD.SetFontColor(pk.color2);
    LCD.FillCircle(pk.x, pk.y, PLAYER_RADIUS);
    // Scoreboard draw
    LCD.SetFontColor(0xe33b3b);
    LCD.SetFontScale(1.2);
    LCD.WriteAt(p1.score, 125, 24);
    LCD.WriteAt(p2.score, 180, 24);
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
bool checkPlayerBounds(Player &p)
{

    if (p.y > 168)
    {
        p.y = 168;
    }
    else if (p.y < 71)
    {
        p.y = 71;
    }

    if (p.playerNum == 1)
    {
        if (p.x > 153)
        {
            p.x = 153;
        }
        else if (p.x < 55)
        {
            p.x = 55;
        }
    }
    else if (p.playerNum == 2)
    {
        if (p.x > 264)
        {
            p.x = 264;
        }
        else if (p.x < 166)
        {
            p.x = 166;
        }
    }
}

void collisionCheck(Player &p1, Player &p2, Puck &pk)
{
    int d = PLAYER_RADIUS * 2; // Theoretical diameter between puck and player

    if (pow(p1.x - pk.x, 2) + pow(p1.y - pk.y, 2) <= pow(d, 2))
    {
        float collisionVector[2] = {pk.x - p1.x, pk.y - p1.y};
        float combinedVector[2] = {collisionVector[0] + pk.velocity[0], collisionVector[1] + pk.velocity[1]};
        float magnitude = sqrt(pow(combinedVector[0], 2) + pow(combinedVector[1], 2));
        float combinedUnitVector[2] = {combinedVector[0] / magnitude, combinedVector[1] / magnitude};
        pk.velocity[0] = combinedUnitVector[0] * pk.speed;
        pk.velocity[1] = combinedUnitVector[1] * pk.speed;
        pk.lastHit = 0;
    }
    if (pow(p2.x - pk.x, 2) + pow(p2.y - pk.y, 2) <= pow(d, 2))
    {
        float collisionVector[2] = {pk.x - p2.x, pk.y - p2.y};
        float combinedVector[2] = {collisionVector[0] + pk.velocity[0], collisionVector[1] + pk.velocity[1]};
        float magnitude = sqrt(pow(combinedVector[0], 2) + pow(combinedVector[1], 2));
        float combinedUnitVector[2] = {combinedVector[0] / magnitude, combinedVector[1] / magnitude};
        pk.velocity[0] = combinedUnitVector[0] * pk.speed;
        pk.velocity[1] = combinedUnitVector[1] * pk.speed;
        pk.lastHit = 1;
    }
}
void checkPuckBounds(Puck &pk)
{
    // reflection on x
    if (pk.x > 264)
    {
        pk.x = 264;
        pk.velocity[0] *= -0.95;
    }
    else if (pk.x < 55)
    {
        pk.x = 55;
        pk.velocity[0] *= -0.95;
    }
    // reflection on y
    if (pk.y > 168)
    {
        pk.y = 168;
        pk.velocity[1] *= -0.95;
    }
    else if (pk.y < 71)
    {
        pk.y = 71;
        pk.velocity[1] *= -0.95;
    }
}

void updatePuck(Puck &pk)
{
    pk.x = round(pk.x + pk.velocity[0]);
    pk.y = round(pk.y + pk.velocity[1]);
    pk.velocity[0] *= 0.995;
    pk.velocity[1] *= 0.995;
}

bool goalCheck(Player &p1, Player &p2, Puck &pk)
{
    if (pk.y < 138 && pk.y > 101)
    {
        LCD.SetFontScale(0.8);
        if (pk.x < 56)
        {
            LCD.SetFontColor(p2.color2);
            LCD.WriteAt("+1 point to P2", 20, 194);
            p2.score += 1;
            if (p2.score > 5)
            {
                LCD.WriteAt("Game over, P2 wins", 20, 250);
            }
            return true;
        }
        else if (pk.x > 260)
        {
            LCD.SetFontColor(p1.color2);
            LCD.WriteAt("+1 point to P1", 20, 194);
            p1.score += 1;
            if (p1.score > 5)
            {
                LCD.WriteAt("Game over, P1 wins", 20, 250);
            }
            return true;
        }
    }
    return false;
    // Bottom left y = 138
    // Top y = 101
}