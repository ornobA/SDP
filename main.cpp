#include <FEHLCD.h>
#include <FEHImages.h>
#include <FEHKeyboard.h>
#include <cmath>
#include <string>
#include <fstream>
using namespace std;

// Fun Electronic Hockey v1.0
// Written by Ornob Amin and Yash Patel

#define FRAME_TIME 15 // Duration of 1 frame (ms)
#define PLAYER_RADIUS 5 // Radius of player sprite (px)

// Image declarations
FEHImage bg1("backgroundEasy.png"), bg2("backgroundMed.png"), bg3("backgroundHard.png");
FEHImage table1("onePlayerTable.png"), table2("twoPlayerTable.png");
// File declarations
fstream statFile("winRecord.txt");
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

int difficultyScreen();

void newRound(int, int, int);
void renderStep(Player, Player, Puck);
void inputCheck(Player &);
bool checkPlayerBounds(Player &);
void collisionCheck(Player &, Player &, Puck &);
void checkPuckBounds(Puck &);
bool goalCheck(Player &, Player &, Puck &);
void updatePuck(Puck &);

// Global variables
int scoreArray[2] = {0, 0};
int winArray[2] = {0, 0};
int difficulty = 1;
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
    Player(int number, int playerScore, int mode)
    {
        score = playerScore;
        if (number == 1) // Player 1
        {
            x = 104;
            y = 120;
            playerNum = number;
            controlMode = 1; // Player 1 is set to use WASD
            color1 = 0xc0e2ed;
            color2 = 0x5d8c9c;
        }
        else if (number == 2) // Player 2
        {
            x = 216;
            y = 120;
            playerNum = number;
            controlMode = 2; // Player 2 is set to use Arrow Keys
            color1 = 0xedc0cb;
            color2 = 0x9c5d7d;
        }
        else
        {
            x = 0;
            y = 0;
        }
        if (mode == 1){ // Easy mode

        }
        else if (mode == 2){ // Hard mode
            speed = 6;
        }
        else { // Default case
            speed = 2;
        }
    }
};

class Puck
{
public:
    int x;
    int y;
    int speed;
    int r = 5; // Radius
    int color1 = 0x292929; // Edge color
    int color2 = 0x636363; // Fill color
    float velocity[2] = {0, 0}; // {Vx, Vy}
    Puck(int mode)
    {
        x = 160;
        y = 120;
        if (mode == 1) // Easy mode
        { 
            speed = 5;
        }
        else if (mode == 2) // Hard mode
        {
            speed = 10;
        }
        else // Defult case
        { 
            speed = 2;
        }
    }
};

int main()
{
    while(1){
        introScreenLoop();
        difficulty = difficultyScreen();
        while(scoreArray[0] < 5 && scoreArray[1] < 5){
            newRound(scoreArray[0], scoreArray[1], difficulty);
        }
        statFile << 0 << " " << winArray[0] << " " << winArray[1] << endl;
        statFile << 1 << " " << scoreArray[0] << " " << scoreArray[1] << endl;
        scoreArray[0] = 0;
        scoreArray[1] = 0;
    }
}
void newRound(int p1Score, int p2Score, int difficultyMode)
{
    // Clear background
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    bg1.Draw(0, 0);
    table2.Draw(0, 0);
    Player p1(1, p1Score, difficultyMode), p2(2, p2Score, difficultyMode);
    Puck pk(difficultyMode);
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
            scoreArray[0] = p1.score;
            scoreArray[1] = p2.score;
            break;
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

    while (!LCD.Touch(&touchX, &touchY))
    {}
    while (LCD.Touch(&touchX, &touchY))
    {}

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
}

int difficultyScreen(){
    bg3.Draw(0, 0);
    LCD.SetFontColor(0xc7db76);
    LCD.SetFontScale(0.8);
    // 320 by 240
    LCD.DrawRectangle(30, 70, 120, 60);
    LCD.WriteAt("Easy", 40, 80);
    LCD.DrawRectangle(170, 70, 120, 60);
    LCD.WriteAt("Hard", 180, 80);
    // LCD.DrawRectangle(30, 150, 120, 60);
    // LCD.WriteAt("Hard", 40, 160);
    int touchX, touchY;

    while (!LCD.Touch(&touchX, &touchY))
    {}
    while (LCD.Touch(&touchX, &touchY))
    {}

    if (touchX > 30 && touchX < 150 && touchY > 70 && touchY < 130)
    {
        return 1;
    }
    else if (touchX > 170 && touchX < 290 && touchY > 70 && touchY < 130)
    {
        return 2;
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
    statFile.seekg(0, fstream::beg);
    char gamesWon[2];
    statFile.read(gamesWon, 2);

    string p1Str = "Player 1 has won "s + gamesWon[0]  + " games."s;
    string p2Str = "Player 2 has won "s + gamesWon[1]  + " games."s;
    
    LCD.WriteAt(p1Str, 15, 60);
    LCD.WriteAt(p2Str, 15, 75);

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
    if (difficulty == 1){
        bg1.Draw(0, 0);
    }
    else if (difficulty == 2){
        bg3.Draw(0,0);
    }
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
    }
    if (pow(p2.x - pk.x, 2) + pow(p2.y - pk.y, 2) <= pow(d, 2))
    {
        float collisionVector[2] = {pk.x - p2.x, pk.y - p2.y};
        float combinedVector[2] = {collisionVector[0] + pk.velocity[0], collisionVector[1] + pk.velocity[1]};
        float magnitude = sqrt(pow(combinedVector[0], 2) + pow(combinedVector[1], 2));
        float combinedUnitVector[2] = {combinedVector[0] / magnitude, combinedVector[1] / magnitude};
        pk.velocity[0] = combinedUnitVector[0] * pk.speed;
        pk.velocity[1] = combinedUnitVector[1] * pk.speed;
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

// goalCheck determines whether the puck is touching a goal region,
// and awards points based on which goal was touched.
// Additionally, goalCheck determines if either player has obtained
// enough points to end the round
bool goalCheck(Player &p1, Player &p2, Puck &pk)
{
    if (pk.y < 138 && pk.y > 101)
    {
        LCD.SetFontScale(0.8);
        if (pk.x < 56)
        {
            p2.score += 1;
            renderStep(p1, p2, pk); //Redraw with new scores
            LCD.SetFontColor(p2.color2);
            LCD.WriteAt("+1 point to P2", 20, 194);
            
            if (p2.score >= 5)
            {
                LCD.SetFontScale(1.3);
                winArray[1] += 1;
                LCD.WriteAt("Game over, P2 wins", 5, 100);
            }
            return true;
        }
        else if (pk.x > 260)
        {
            p1.score += 1;
            renderStep(p1, p2, pk); //Redraw with new scores
            LCD.SetFontColor(p1.color2);
            LCD.WriteAt("+1 point to P1", 20, 194);
            if (p1.score >= 5)
            {
                winArray[0] += 1;
                LCD.SetFontScale(1.3);
                LCD.WriteAt("Game over, P1 wins", 5, 100);
            }
            return true;
        }
    }
    return false;
}