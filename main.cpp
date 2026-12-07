/* Fun Electronic Hockey pre-release version
   Written by Ornob Amin and Yash Patel      */

// Preprocessor directives
#include <FEHLCD.h>
#include <FEHImages.h>
#include <FEHKeyboard.h>
#include <cmath>
#include <string>
#include <fstream>
using namespace std;

// Constants
#define FRAME_TIME 5 // Duration of 1 frame (ms)
#define RADIUS 5 // Radius of player and puck sprite (px)

// Image declarations (not all in use)
FEHImage bg1("backgroundEasy.png"), bg2("backgroundMed.png"), bg3("backgroundHard.png"); // Backgrounds
FEHImage table1("onePlayerTable.png"), table2("twoPlayerTable.png"); //Tables

// File declarations
fstream statFile;

// Class prototypes
class Player; // Player object
class Puck; // Puck object

// Pre-round function prototypes
void introScreenLoop(); // Loops intro screen and launches sub menus (main game, controls screen, statistics screen, credits screen)
int  introScreen(); // Creates intro screen
int  difficultyScreen(); // Creates difficulty selection screen. Returns the difficulty selected (1: easy, 2: hard)
void controlsScreen(); // Creates controls screen
void statisticsScreen(); // Creates statistics screen
void creditsScreen(); // Creates credits screen

// Gameplay function prototypes
void newRound(int, int, int); // Runs one round of gameplay (until a score occurs)
void renderStep(Player, Player, Puck); // Generate each frame based on difficulty mode and object positions
void inputCheck(Player &); // Allow keyboard input to affect player position
void checkPlayerBounds(Player &); // Check if player is colliding with walls and preventing them from leaving field of play
void collisionCheck(Player &, Player &, Puck &); // Check if either player is interacting with puck and adjust puck velocity accordingly
void checkPuckBounds(Puck &); // Check if the puck is colliding a wall and reflect puck's velocity accordingly
bool goalCheck(Player &, Player &, Puck &);  // Determine if a goal has been scored and if any player has won the round (earned 5 points). Returns true if a point has been scored, false if not
void updatePuck(Puck &); // Update puck position and velocity

// Post-round function prototypes
bool saveData(); // Saves statistics to external file

// Global variables
int scoreArray[2] = {0, 0}; // Score array for current round
int scoreArraySession[2] = {0, 0}; // Score array for current session
int scoreArrayCumulative[2]; // Lifetime score array
int winArray[2] = {0, 0}; // Win array for current session
int winArrayCumulative[2]; // Lifetime win array
int winner; // Winner of previous round, 1 = Player 1, 2 = Player 2
int difficulty = 1; // 1 = Easy, 2 = Medium, 3 = Hard

// Class definitions
class Player // Player object
{
public:
    int x;
    int y;
    bool isMoving;
    int score = 0;
    int speed;
    int playerNum; // 1 = Player 1, 2 = Player 2
    int controlMode; // 1 = WASD, 2 = Arrow Keys
    int color;
    Player(int number, int playerScore, int mode)
    {
        score = playerScore; // Setting the player score

        // Player specific settings
        if (number == 1) // Player 1
        {
            x = 104;
            y = 120;
            playerNum = number;
            controlMode = 1; // Player 1 is set to use WASD
            // color = 0x5d8c9c; // Blue
            color = 0x8b1010; // Scarlet
        }
        else if (number == 2) // Player 2
        {
            x = 216;
            y = 120;
            playerNum = number;
            controlMode = 2; // Player 2 is set to use Arrow Keys
            // color = 0x9c5d7d; // Red
            color = 0x696a6a; // Gray
        }

        // Mode settings
        if (mode == 1){ // Easy mode
            speed = 1;
        }
        else if (mode == 2){ // Hard mode
            speed = 2;
        }
        else if (mode == 3){ // Hard mode
            speed = 3;
        }
    }
};

class Puck // Puck object
{
public:
    int x;
    int y;
    int speed;
    int color = 0x532821; // Dark brown
    int centerColor = 0xb75a49; // Light brown
    float velocity[2] = {0, 0}; // {Vx, Vy}
    Puck(int mode)
    {
        x = 160;
        y = 120;
        if (mode == 1) // Easy mode
        { 
            speed = 3;
        }
        else if (mode == 2) // Hard mode
        {
            speed = 4;
        }
        else if (mode == 3) // Hard mode
        {
            speed = 5;
        }
    }
};

// Function definitions
int main()
{
    do
    {
        introScreenLoop(); // Intro screen
        difficulty = difficultyScreen(); // Get difficulty
        scoreArray[0] = scoreArray[1] = 0; // Reset player scores
        winner = -1; // Reset winner
        while(scoreArray[0] < 5 && scoreArray[1] < 5){ // Loop until either player scores 5 points
            newRound(scoreArray[0], scoreArray[1], difficulty); // Gameplay loop
        }
    }
    while (saveData()); // Program ends if saving encounters an error
    LCD.Clear(); // This code only runs if a save error occurs
    LCD.SetFontColor(0xFF0000);
    LCD.SetFontScale(1);
    LCD.WriteLine("Error: Unable to save file. Closing program...");
    Sleep(2000);
}

// Pre-round function definitions
void introScreenLoop() // Loops intro screen and launches sub menus (main game, controls screen, statistics screen, credits screen)
{
    bool ready = false; // Do the players want to start game?
    while (ready == false)
    {
        int menuToOpen = introScreen(); // What do the players want to do?
        if (menuToOpen == 1)
        {
            ready = true; // Start the game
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

int introScreen() // Creates intro screen
{
    // Draw the intro screen
    LCD.Clear();
    bg1.Draw(0, 0);
    // Create buttons
    LCD.SetFontColor(0x0C1A31);
    LCD.FillRectangle(30, 70, 120, 60);
    LCD.FillRectangle(170, 70, 120, 60);
    LCD.FillRectangle(30, 150, 120, 60);
    LCD.FillRectangle(170, 150, 120, 60);
    // Create text and button outline
    LCD.SetFontScale(1.2);
    // Text shadow
    LCD.SetFontColor(0x000000);
    LCD.WriteAt("Fun Electronic Hockey", 14, 27);
    // Real Text
    LCD.SetFontColor(0xc7db76);
    LCD.WriteAt("Fun Electronic Hockey", 15, 28);
    LCD.SetFontScale(0.8);
    // Text shadow
    LCD.SetFontColor(0x000000);
    LCD.WriteAt("Play", 39, 79);
    LCD.WriteAt("Controls", 179, 79);
    LCD.WriteAt("Statistics", 39, 159);
    LCD.WriteAt("Credits", 179, 159);
    // Real Text and box outlines
    LCD.SetFontColor(0xc7db76);
    LCD.DrawRectangle(31, 71, 118, 58);
    LCD.WriteAt("Play", 40, 80);
    LCD.DrawRectangle(171, 71, 118, 58);
    LCD.WriteAt("Controls", 180, 80);
    LCD.DrawRectangle(31, 151, 118, 58);
    LCD.WriteAt("Statistics", 40, 160);
    LCD.DrawRectangle(171, 151, 118, 58);
    LCD.WriteAt("Credits", 180, 160);
    // Player interaction
    int touchX, touchY;
    // Wait for player to click
    while (LCD.Touch(&touchX, &touchY)){}
    while (!LCD.Touch(&touchX, &touchY)){}

    if (touchX > 30 && touchX < 150 && touchY > 70 && touchY < 130)
    {
        return 1; // Start game
    }
    else if (touchX > 170 && touchX < 290 && touchY > 70 && touchY < 130)
    {
        return 2; // Controls screen
    }
    else if (touchX > 30 && touchX < 150 && touchY > 150 && touchY < 210)
    {
        return 3; // Statistic screen
    }
    else if (touchX > 170 && touchX < 290 && touchY > 150 && touchY < 210)
    {
        return 4; // Credits screen
    }
}

int difficultyScreen() // Creates difficulty selection screen. Returns the difficulty selected (1: easy, 2: hard)
{
    // Draw difficulty selection screen
    LCD.Clear();
    bg1.Draw(0, 0);
    LCD.SetFontScale(1.2);
    // Text shadow
    LCD.SetFontColor(0x00000);
    LCD.WriteAt("Select your difficulty", 4, 27);
    LCD.SetFontColor(0xc7db76);
    LCD.WriteAt("Select your difficulty", 5, 28);
    // Create buttons
    LCD.SetFontScale(0.8);
    // Easy
    LCD.SetFontColor(0x0C1A31);
    LCD.FillRectangle(30, 70, 120, 60);
    // Medium
    LCD.SetFontColor(0x0C3117);
    LCD.FillRectangle(170, 70, 120, 60);
    // Hard
    LCD.SetFontColor(0x310C12);
    LCD.FillRectangle(100, 150, 120, 60);
    // Text shadow
    LCD.SetFontColor(0x000000);
    LCD.WriteAt("Easy", 39, 79);
    LCD.WriteAt("Medium", 179, 79);
    LCD.WriteAt("Hard", 109, 159);
    // Create text and outlines
    LCD.SetFontColor(0xc7db76);
    // Easy
    LCD.DrawRectangle(31, 71, 118, 58);
    LCD.WriteAt("Easy", 40, 80);
    // Medium
    LCD.DrawRectangle(171, 71, 118, 58);
    LCD.WriteAt("Medium", 180, 80);
    // Hard
    LCD.DrawRectangle(101, 151, 118, 58);
    LCD.WriteAt("Hard", 110, 160);
    // Player interaction
    int touchX, touchY;
    // Wait for player to click
    while (LCD.Touch(&touchX, &touchY)){}
    while (!LCD.Touch(&touchX, &touchY)){}

    if (touchX > 30 && touchX < 150 && touchY > 70 && touchY < 130)
    {
        return 1; // Easy mode
    }
    else if (touchX > 170 && touchX < 290 && touchY > 70 && touchY < 130)
    {
        return 2; // Hard mode
    }
    else if (touchX > 100 && touchX < 230 && touchY > 150 && touchY < 210)
    {
        return 3; // Hard mode
    }
}

void controlsScreen() // Creates controls screen
{
    // Draw controls screen
    LCD.Clear();
    bg1.Draw(0, 0);
    LCD.SetFontScale(1.2);
    // Text shadow
    LCD.SetFontColor(0x000000);
    LCD.WriteAt("Controls", 14, 29);
    // Text
    LCD.SetFontColor(0xc7db76);
    LCD.WriteAt("Controls", 15, 30);
    LCD.SetFontScale(0.8);
    // Body text
    LCD.SetFontColor(0xc7db76);
    LCD.WriteAt("The goal of the game is to", 20, 55);
    LCD.WriteAt("score 5 points by pushing the", 20, 70);
    LCD.WriteAt("buckeye into the opponent's goal.", 20, 85);
    LCD.WriteAt("Player 1: Use WASD to move mallet.", 20, 120);
    LCD.WriteAt("Player 2: Use Arrow Keys to move", 20, 140);
    LCD.WriteAt("mallet.", 20, 160);
    // Text shadow
    LCD.SetFontScale(1);
    LCD.SetFontColor(0x000000);
    LCD.WriteAt("Touch screen to exit.", 14, 179);
    // Text
    LCD.SetFontColor(0xc7db76);
    LCD.WriteAt("Touch screen to exit.", 15, 180);
    // Player interaction
    int touchX, touchY;
    // Wait for player to click
    while (LCD.Touch(&touchX, &touchY)){}
    while (!LCD.Touch(&touchX, &touchY)){}
    introScreen(); // Return to intro screen
}

void statisticsScreen() // Creates statistics screen
{
    // File management
    statFile.open("statistics.txt", ios::in); // Open file for reading
    statFile >> winArrayCumulative[0] >> winArrayCumulative[1] >> scoreArrayCumulative[0] >> scoreArrayCumulative[1];
    statFile.close(); // Close file to free system resources and prevent errors in saveData

    // Draw statistics screen
    LCD.Clear();
    bg3.Draw(0, 0);

    // Text shadow
    LCD.SetFontScale(1.2);
    LCD.SetFontColor(0x000000);
    LCD.WriteAt("Statistics", 14, 9);
    LCD.SetFontScale(1);
    LCD.WriteAt("Rounds won:", 14, 34);
    LCD.WriteAt("Goals scored:", 14, 99);
    LCD.WriteAt("P1", 169, 34);
    LCD.WriteAt("P2", 219, 34);
    LCD.SetFontColor(0x000000);
    LCD.WriteAt("Touch screen to exit.", 14, 179);

    // Text
    LCD.SetFontScale(1.2);
    LCD.SetFontColor(0xc7db76);
    LCD.WriteAt("Statistics", 15, 10);
    LCD.SetFontScale(1);
    LCD.SetFontColor(0xebae34);
    LCD.WriteAt("Rounds won:", 15, 35);
    LCD.SetFontColor(0x67d93b);
    LCD.WriteAt("Goals scored:", 15, 100);
    LCD.SetFontColor(0x5d8c9c);
    LCD.WriteAt("P1", 170, 35);
    LCD.SetFontColor(0x9c5d7d);
    LCD.WriteAt("P2", 220, 35);
    LCD.SetFontColor(0xc7db76);
    LCD.WriteAt("Touch screen to exit.", 15, 180);

    // Display statistics
    LCD.SetFontColor(0xffffff);
    LCD.WriteAt(to_string(winArrayCumulative[0]), 175, 55);
    LCD.WriteAt(to_string(winArrayCumulative[1]), 225, 55);
    LCD.WriteAt(to_string(winArray[0]), 175, 75);
    LCD.WriteAt(to_string(winArray[1]), 225, 75);
    LCD.WriteAt(to_string(scoreArrayCumulative[0]), 175, 120);
    LCD.WriteAt(to_string(scoreArrayCumulative[1]), 225, 120);
    LCD.WriteAt(to_string(scoreArraySession[0]), 175, 140);
    LCD.WriteAt(to_string(scoreArraySession[1]), 225, 140);
    LCD.WriteAt(to_string(scoreArray[0]), 175, 160);
    LCD.WriteAt(to_string(scoreArray[1]), 225, 160);
    LCD.SetFontScale(0.8);
    LCD.WriteAt("Total:", 20, 55);
    LCD.WriteAt("This session:", 20, 75);
    LCD.WriteAt("Total:", 20, 120);
    LCD.WriteAt("This session:", 20, 140);
    LCD.WriteAt("Last Round:", 20, 160);

    // Player interaction
    int touchX, touchY;

    // Wait for player to click

    while (LCD.Touch(&touchX, &touchY)){}
    while (!LCD.Touch(&touchX, &touchY)){}
    introScreen(); // Return to intro screen
}

void creditsScreen() // Creates credits screen
{
    // Draw credits screen
    LCD.Clear();
    bg3.Draw(0, 0);
    LCD.SetFontScale(1.2);
    // Text shadow
    LCD.SetFontColor(0x000000);
    LCD.WriteAt("Credits", 14, 29);
    // Text
    LCD.SetFontColor(0xc7db76);
    LCD.WriteAt("Credits", 15, 30);
    LCD.SetFontScale(0.8);
    LCD.WriteAt("Fun Electronic Hockey was", 15, 65);
    LCD.WriteAt("developed by Yash Patel", 15, 80);
    LCD.WriteAt("and Ornob Amin.", 15, 95);

    LCD.SetFontScale(1);
    // Text shadow
    LCD.SetFontColor(0x000000);
    LCD.WriteAt("Touch screen to exit.", 14, 179);
    // Text
    LCD.SetFontColor(0xc7db76);
    LCD.WriteAt("Touch screen to exit.", 15, 180);
    // Player interaction
    int touchX, touchY;
    // Wait for player to click
    while (LCD.Touch(&touchX, &touchY)){}
    while (!LCD.Touch(&touchX, &touchY)){}
    introScreen(); // Return to intro screen
}

// Gameplay function definitions
void newRound(int p1Score, int p2Score, int difficultyMode) // Runs one round of gameplay (until a score occurs)
{
    LCD.SetBackgroundColor(BLACK); 
    LCD.Clear(); // Remove previous frame
    Player p1(1, p1Score, difficultyMode), p2(2, p2Score, difficultyMode); // Create two player objects
    Puck pk(difficultyMode); // Create puck object
    renderStep(p1, p2, pk); // Draw the background, players, and puck to the screen
    while (1)
    {
        
        // Gather player inputs
        inputCheck(p1);
        inputCheck(p2);
        // Keep players on the board
        checkPlayerBounds(p1);
        checkPlayerBounds(p2);
        // Check if players interact with puck and update puck
        collisionCheck(p1, p2, pk);
        checkPuckBounds(pk);
        updatePuck(pk);
        renderStep(p1, p2, pk); // Draw changes 
        if (goalCheck(p1, p2, pk)) // If a goal is scored
        {
            LCD.Update();
            //  Update global score
            scoreArray[0] = p1.score;
            scoreArray[1] = p2.score;
            // Pause game to allow for reading
            Sleep(1500 - 250 * difficulty); // Faster intermission for more intense difficulties
            if (winner != -1)
            {
                Sleep(1000); // Sleep an extra second if the game has been won
            }
            break; // Move on to next round
        }
        LCD.Update();
        collisionCheck(p1, p2, pk); // Check if players interact with puck
        Sleep(FRAME_TIME);
    }
}

void renderStep(Player p1, Player p2, Puck pk) // Generate each frame based on difficulty mode and object positions
{
    // Clear the previous frame
    LCD.SetBackgroundColor(BLACK);
    LCD.Clear();
    // Different difficulty backgrounds
    if (difficulty == 1){
        bg1.Draw(0, 0); // Blue
    }
    else if (difficulty == 2){
        bg2.Draw(0,0); // Red
    }
    else if (difficulty == 3){
        bg3.Draw(0,0); // Red
    }
    table2.Draw(0, 0);
    // Player 1 Draw
    LCD.SetFontColor(p1.color);
    LCD.FillCircle(p1.x, p1.y, RADIUS);
    // Player 2 Draw
    LCD.SetFontColor(p2.color);
    LCD.FillCircle(p2.x, p2.y, RADIUS);
    // Puck Draw
    LCD.SetFontColor(pk.color);
    LCD.FillCircle(pk.x, pk.y, RADIUS);
    LCD.SetFontColor(pk.centerColor);
    LCD.FillCircle(pk.x - 1, pk.y - 1, RADIUS / 2);
    // Scoreboard draw
    LCD.SetFontColor(0xe33b3b);
    LCD.SetFontScale(1.2);
    LCD.WriteAt(p1.score, 125, 24);
    LCD.WriteAt(p2.score, 180, 24);
}

void inputCheck(Player &p) // Allow keyboard input to affect player position
{
    if (p.controlMode == 1) // WASD keys (Player 1)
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
            p.isMoving = true;
        }
        else
        {
            p.isMoving = false;
        }
    }
    else if (p.controlMode == 2) // Arrow keys (Player 2)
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

void checkPlayerBounds(Player &p) // Check if player is colliding with walls and preventing them from leaving field of play
{
    // Y-bounds for both players
    if (p.y > 168) // Too low
    {
        p.y = 168;
    }
    else if (p.y < 71) // Too high
    {
        p.y = 71;
    }

    if (p.playerNum == 1) // Player 1 x-bounds
    {
        if (p.x > 151) // Too far right
        {
            p.x = 151;
        }
        else if (p.x < 55) // Too far left
        {
            p.x = 55;
        }
    }
    else if (p.playerNum == 2) // Player 2 x-bounds 
    {
        if (p.x > 264) // Too far right
        {
            p.x = 264;
        }
        else if (p.x < 169) // Too far left
        {
            p.x = 169;
        }
    }
}

void collisionCheck(Player &p1, Player &p2, Puck &pk) // Check if either player is interacting with puck and adjust puck velocity accordingly
{
    int distance = RADIUS * 2; // Distance between puck and player
    if (pow(p1.x - pk.x, 2) + pow(p1.y - pk.y, 2) <= pow(distance, 2)) // Check if Player 1 has touched the puck
    {
        float collisionVector[2] = {pk.x - p1.x, pk.y - p1.y}; // Get the distance between Player 1 and puck {x, y}
        float combinedVector[2] = {collisionVector[0] + pk.velocity[0], collisionVector[1] + pk.velocity[1]}; // Add the distance vector to puck's current velocity vector (this is the puck's new direction)
        float magnitude = sqrt(pow(combinedVector[0], 2) + pow(combinedVector[1], 2)); // Magnitude of puck's new velocity
        float combinedUnitVector[2] = {combinedVector[0] / magnitude, combinedVector[1] / magnitude}; // Calculate unit vector of puck velocity
        // Set the magnitude of puck velocity (speed)
        pk.velocity[0] = combinedUnitVector[0] * pk.speed;
        pk.velocity[1] = combinedUnitVector[1] * pk.speed;
    }
    if (pow(p2.x - pk.x, 2) + pow(p2.y - pk.y, 2) <= pow(distance, 2)) // Check if Player 2 has touched the puck
    {
        float collisionVector[2] = {pk.x - p2.x, pk.y - p2.y}; // Get the distance between Player 2 and the puck {x, y}
        float combinedVector[2] = {collisionVector[0] + pk.velocity[0], collisionVector[1] + pk.velocity[1]}; // Add the distance vector to puck's current velocity vector (this is the puck's new direction)
        float magnitude = sqrt(pow(combinedVector[0], 2) + pow(combinedVector[1], 2)); // Magnitude of puck's new velocity
        float combinedUnitVector[2] = {combinedVector[0] / magnitude, combinedVector[1] / magnitude};  // Calculate unit vector of puck velocity
        // Set the magnitude of puck velocity (speed)
        pk.velocity[0] = combinedUnitVector[0] * pk.speed;
        pk.velocity[1] = combinedUnitVector[1] * pk.speed;
    }
}

void checkPuckBounds(Puck &pk) // Check if the puck is colliding a wall and reflect puck's velocity accordingly
{
    // X-axis
    if (pk.x > 264) // Right wall
    {
        pk.x = 264;
        pk.velocity[0] *= -0.95; // Small loss in speed from bounce
    }
    else if (pk.x < 55) // Left wall
    {
        pk.x = 55;
        pk.velocity[0] *= -0.95; // Small loss in speed from bounce
    }
    // Y-axis
    if (pk.y > 168) // Bottom wall
    {
        pk.y = 168;
        pk.velocity[1] *= -0.95; // Small loss in speed from bounce
    }
    else if (pk.y < 71) // Top wall
    {
        pk.y = 71;
        pk.velocity[1] *= -0.95; // Small loss in speed from bounce
    }
}

bool goalCheck(Player &p1, Player &p2, Puck &pk) // Determine if a goal has been scored and if any player has won the round (earned 5 points). Returns true if a point has been scored, false if not
{
    if (pk.y < 138 && pk.y > 101) // Is the puck's Y-coordinate within the goal?
    {
        LCD.SetFontScale(0.8);
        if (pk.x < 56) // In player 1's goal
        {
            p2.score += 1;
            renderStep(p1, p2, pk); // Redraw frame with new scores
            LCD.SetFontColor(p2.color);
            LCD.WriteAt("+1 point to P2", 20, 194);
            if (p2.score >= 5) // Player 2 has won
            {
                winArray[1] += 1; // Update number of wins
                winner = 2;
                LCD.SetFontScale(1.4);
                LCD.SetFontColor(0x000000);
                LCD.WriteAt("Game over, P2 wins", 5, 100);
            }
            return true; // A point has been scored
        }
        else if (pk.x > 260)  // In player 2's goal
        {
            p1.score += 1;
            renderStep(p1, p2, pk); //Redraw frame with new scores
            LCD.SetFontColor(p1.color);
            LCD.WriteAt("+1 point to P1", 20, 194);
            if (p1.score >= 5) // Player 1 has won
            {
                winArray[0] += 1; // Update number of wins
                winner = 1;
                LCD.SetFontScale(1.4);
                LCD.SetFontColor(0x000000);
                LCD.WriteAt("Game over, P1 wins", 5, 100);
            }
            return true; // A point has been scored
        }
    }
    return false; // A point has not been scored
}

void updatePuck(Puck &pk) // Update puck position and velocity
{
    // Update puck location based on velocity
    pk.x = round(pk.x + pk.velocity[0]);
    pk.y = round(pk.y + pk.velocity[1]);
    // Reduce velocity (friction)
    pk.velocity[0] *= 0.995;
    pk.velocity[1] *= 0.995;
}

bool saveData()
{
    statFile.open("statistics.txt", ios::in); // Load file for reading
    // Obtain old persistent stat values
    if (statFile >> winArrayCumulative[0] >> winArrayCumulative[1] >> scoreArrayCumulative[0] >> scoreArrayCumulative[1]){}
    else 
    {
        return false; // Failed to retrieve data
    }
    statFile.close(); // Close file

    // Increment wins based on round winner
    if (winner == 1)
    {
        winArrayCumulative[0] += 1;   
    }
    else if (winner == 2)
    {
        winArrayCumulative[1] += 1;
    }

    // Increment score values for session and lifetime tracking
    scoreArraySession[0] += scoreArray[0];
    scoreArraySession[1] += scoreArray[1];
    scoreArrayCumulative[0] += scoreArray[0];
    scoreArrayCumulative[1] += scoreArray[1];

    // File output
    statFile.open("statistics.txt", ios::out | ios::trunc); // Clears statistics file while opening with write permissions
    statFile << winArrayCumulative[0] << " " << winArrayCumulative[1] << endl;
    statFile << scoreArrayCumulative[0] << " " << scoreArrayCumulative[1] << endl;
    statFile.close(); // Close file to free system resources and prevent errors in statisticsScreen
    return true; // Retrieved data successfully
}
