#include <iostream>
#include <raylib.h>

using namespace std;

const int tankSPEED = 3;  
const int bulletSPEED = 9;
const int maxbullets = 25;

class RealMusic
{
public:
    Sound bulletsound, gameover;
    Music gamemusic;
    // data types given by raylib
public:
    RealMusic()
    {
        InitAudioDevice(); // Initialize and load audio
        gamemusic = LoadMusicStream("music1.mp3");
        bulletsound = LoadSound("sound.wav");
        gameover = LoadSound("gameover.mp3");
    }
    ~RealMusic()
    {
        UnloadSound(bulletsound);
        UnloadSound(gameover);
        CloseAudioDevice();
    }
};

class Tank; // forward declaration of Tank class
class Bullet; // forward declaration of Tank Bullet

float getPosX(Tank &otherTank); 
float getPosY(Tank &otherTank); // forward declaration of a friend function to access Tank class objects



class Rectangles // class defines all the rectangles in the map and checks collision
{

    Rectangle rec1 = {95, 490 + 50, 62, 200};
    Rectangle rec2 = {95, 670 + 40, 275, 65};

    Rectangle rec3 = {50, 368 + 82, 100, 60};
    Rectangle rec4 = {675, 368 + 82, 100, 60};

    Rectangle rec5 = {100 + 10, 270 + 82, 171, 51};
    Rectangle rec6 = {101 + 5, 100 + 82, 55, 180};

    Rectangle rec7 = {220, 280 + 120, 55 + 10, 255 - 20};
    Rectangle rec8 = {225, 520 + 74, 285 + 5, 55 + 9};

    Rectangle rec9 = {625 - 15, 100 + 82, 120, 70};
    Rectangle rec10 = {675 - 15, 170 + 82, 70, 55};

    Rectangle rec11 = {470 - 10, 170 + 82, 105, 98};
    Rectangle rec12 = {470 - 10, 130 + 82, 30, 98};

    Rectangle rec13 = {225, 175 + 82, 105, 51};
    Rectangle rec14 = {255 + 65, 175 + 82, 50 + 10, 160};
    Rectangle rec15 = {225 + 94, 175 + 135 + 82, 275 + 5, 60};
    // SUGMA BALLS
    Rectangle rec16 = {375, 420 + 82, 200, 52};
    Rectangle rec17 = {570, 420 + 82, 52, 269};
    Rectangle rec18 = {5, 5 + 82, 49, 800};

    Rectangle rec19 = {54, 5 + 82, 800, 49};
    Rectangle rec20 = {770 - 20, 5 + 82, 49, 800};
    Rectangle rec21 = {5, 745 + 62, 800, 49};

    Rectangle arr[21] = {rec1, rec2, rec3, rec4, rec5, rec6, rec7, rec8, rec9, rec10, rec11, rec12, rec13, rec14, rec15, rec16, rec17, rec18, rec19, rec20, rec21};
    //array of rectangles to iterate easily

public:
    bool isOccupied(Vector2 pos, int direction = 0) // function to check inaccessible areas for bullet
                                                // takes as parameter position of bullet
    {                                           // directions  :  1.W    2.A    3.S    4.D
        bool flag = false; // flag  to check if bullet should be allowed to continue or not
        for (int i = 0; i < 21; i++)
        {
            flag = CheckCollisionPointRec(pos, arr[i]); // prebuilt function by raylib to check collision of point with rectangle
            if (flag == true)
            {
                break; // if point hits unaccessible rectangle return true
            }
        }
        return flag; //return false
    }

    bool isOccupied(Vector2 pos, int direction, Tank &otherTank) // over loaded for tank
    {                                                            
        bool flag;
        // acording to direction 15 pixels added to check for rectangle
        if (direction == 1)
        {
            pos.y -= 15;
        }
        else if (direction == 2)
        {
            pos.x -= 15;
        }
        else if (direction == 3)
        {
            pos.y += 15;
        }
        else if (direction == 4)
        {
            pos.x += 15;
        }

        for (int i = 0; i < 21; i++)
        {
            flag = CheckCollisionPointRec(pos, arr[i]) || (CheckCollisionPointRec(pos, {getPosX(otherTank) - 25, getPosY(otherTank) - 25, 50, 50}));
            if (flag == true)
            {
                break;//if tank is heading towards the otherTank or rectangle
            }
        }
        return flag;
    }
};

class Bullet : public Rectangles // inherits Rectangles to use collision function
{
private:
    Vector2 position; // position of bullets
    Vector2 velocity; // speed /velocity
    Rectangle Hitbox;//HitBox of tank
    bool active; // to activate the bullet with signal
    
    friend class Tank;// declare friend class so Tank can use the private variables

public:

    Bullet() { active = false; } //when object made it will be inactive

    void activate(Vector2 startPos, Vector2 vel)// takes in two parameters starting position and velocity for bullet 
    {
        position = startPos;
        active = true;
        //cout << "true  ";
        velocity = vel;
        // activate bullet
    }

    void drawBullet()
    {
        if (active)
        {
            DrawCircleV(position, 3, WHITE); // bullet draw function
        }
    }

    void update(Tank &enemyTank, Tank &ThatShot); // declaration after class Tank so compiler can see class before function
};

//______________________________________

class Tank : public Rectangles // Represents a player tank
{
private:
    Vector2 position;
    Texture2D texture;
    Image tankImage; //variables to store tank details
    double rotation; //stores how much to rotate tanks png with respect to direction
    int direction;// variable stores which direction tank is facing


    bool Gamewinner;//stores which tank won

    int tankType; // stores which type of tnank it is blue or red

    bool up, down, left, right, shoot; // stores which key has been pressed

    Bullet *bullet; // pointer of bullet class so we can use DMA to make the bullet array

    int BulletsUsed; //stores how many bullets have been used because we count up in bullet array
    int bulletsInMag; // stores bullets left
    
    friend class Bullet;// friend class so bullet can use tank private variables in update function
    
public:


    Tank(int t = 0) : tankType(t) // t = 1 means make tank red , t=2 means make tank blue
    {

        if (tankType == 1) // set position 
        {
            tankImage = LoadImage("newRed1.png"); // loading tanks images
            position = {700,750};
        }
        else
        {
            tankImage = LoadImage("newBlue1.png");
            position ={70,170};
        }

        bulletsInMag = maxbullets; //set bullets
        BulletsUsed = 0;

        texture = LoadTextureFromImage(tankImage);
        UnloadImage(tankImage); // load textrure

        rotation = 0.0; //initially facing up
        Gamewinner = false;
        bullet = new Bullet[maxbullets];//make the array of bullets for the playerTank
    }


    void drawTank() // function uses predefined function to draw tank , takes position to draw
    {
                    //texture to load ,Rectangle source ,                                   //rectangle destination                                                         //origin                                                        //rotation
        DrawTexturePro(texture, Rectangle{0, 0, (float)texture.width, (float)texture.height}, Rectangle{position.x, position.y, (float)texture.width, (float)texture.height}, Vector2{(float)texture.width / 2, (float)texture.height / 2}, rotation, WHITE);
    }

    bool moveTank(Tank &otherTank) // function moves tank
    {

        if (!Gamewinner) // if round is not  over
        {

            if (tankType == 1) // if red check what has been pressed and assign variable
            {
                // Red Tank controls
                up = IsKeyDown(KEY_W) && !IsKeyDown(KEY_S) && !IsKeyDown(KEY_A) && !IsKeyDown(KEY_D) && !isOccupied(position, 1, otherTank);
                left = IsKeyDown(KEY_A) && !IsKeyDown(KEY_S) && !IsKeyDown(KEY_W) && !IsKeyDown(KEY_D) && !isOccupied(position, 2, otherTank);
                down = IsKeyDown(KEY_S) && !IsKeyDown(KEY_A) && !IsKeyDown(KEY_W) && !IsKeyDown(KEY_D) && !isOccupied(position, 3, otherTank);
                right = IsKeyDown(KEY_D) && !IsKeyDown(KEY_S) && !IsKeyDown(KEY_W) && !IsKeyDown(KEY_A) && !isOccupied(position, 4, otherTank);
                shoot = IsKeyPressed(KEY_SPACE);
                if (shoot)
                {
                    if (bulletsInMag > 0){bulletsInMag--;}
                }
            }
            else if (tankType == 2)
            {
                // Blue Tank controls
                up = IsKeyDown(KEY_UP) && !IsKeyDown(KEY_DOWN) && !IsKeyDown(KEY_LEFT) && !IsKeyDown(KEY_RIGHT) && !isOccupied(position, 1, otherTank);
                left = IsKeyDown(KEY_LEFT) && !IsKeyDown(KEY_DOWN) && !IsKeyDown(KEY_UP) && !IsKeyDown(KEY_RIGHT) && !isOccupied(position, 2, otherTank);
                down = IsKeyDown(KEY_DOWN) && !IsKeyDown(KEY_LEFT) && !IsKeyDown(KEY_UP) && !IsKeyDown(KEY_RIGHT) && !isOccupied(position, 3, otherTank);
                right = IsKeyDown(KEY_RIGHT) && !IsKeyDown(KEY_DOWN) && !IsKeyDown(KEY_UP) && !IsKeyDown(KEY_LEFT) && !isOccupied(position, 4, otherTank);
                shoot = IsKeyPressed(KEY_ENTER);
                if (shoot)
                {
                    if (bulletsInMag > 0){bulletsInMag--;}
                }
            }

            if (up)//according to what has been pressed change tanks cordinates and rotation value
            {
                direction = 1;
                position.y -= tankSPEED;
                rotation = 0.0;
            }

            if (left){
                direction = 2;
                position.x -= tankSPEED;
                rotation = 270.0;
            }

            if (down){
                direction = 3;
                position.y += tankSPEED;
                rotation = 180.0;
            }

            if (right){
                direction = 4;
                position.x += tankSPEED;
                rotation = 90.0;
            }

            if (shoot && BulletsUsed < maxbullets){
                //if shoot pressed and not all bullets are used
                Vector2 bulletVelocity; 

                if (direction == 1) // Up
                    bulletVelocity = {0, -bulletSPEED};
                else if (direction == 2) // Left
                    bulletVelocity = {-bulletSPEED, 0};
                else if (direction == 3) // Down
                    bulletVelocity = {0, bulletSPEED};
                else if (direction == 4) // Right
                    bulletVelocity = {bulletSPEED, 0};
                
                bullet[BulletsUsed].activate(position, bulletVelocity);
                BulletsUsed++;
                return true; // function return true if bullet fired successfully
            }
        }
        return false;
    }


    void MoveBullet(Tank &t, Tank &Thatshot) // function takes in reference of tank taht shot and the other tank
    {
        for (int i = 0; i < BulletsUsed; i++)// fot all bullets used
        {
            bullet[i].drawBullet(); //draw bullet
            bullet[i].update(t, Thatshot);//update the bullet
        }
    }

    ~Tank()
    {
        UnloadTexture(texture);
        delete[] bullet;
    }

    void setBulletsInMag(int b){bulletsInMag=b;} // sets how many bulltes are left 
    int getBulletsInMag(){return bulletsInMag;}//returns how many bullets left

    void setBulletsUsed(int x) { BulletsUsed = x; } 
    int getBulletsUsed() { return BulletsUsed; }

    void setwinner(bool w) { Gamewinner = w;} // set true if tank wins
    bool getwinner() { return Gamewinner; } // return current state of tank

    void setPos(Vector2 v){position = v;} // function to set tank

    friend float getPosX(Tank &t) { return t.position.x; } //friend functions that can be used by Rectangle class
    friend float getPosY(Tank &t) { return t.position.y; }


};

void Bullet::update(Tank &enemyTank, Tank &ThatShot) //bullet function
{
    Hitbox = {enemyTank.position.x - 25, enemyTank.position.y - 25, 50, 50};
    if (active)
    {
        if (CheckCollisionPointRec(position, Hitbox))// check if bullet hits tank
        {
            ThatShot.setwinner(true);
            ThatShot.position.x = 900;
            ThatShot.position.y = 900; // if tank win put the tank outside bounds to ensure no unexpected behaviour

            position.x = -5; // if the bullet collides with tank set it out of bounds 
            position.y = -5;
        }

        if (isOccupied(position, 0)) // if bullet hits wall
        {
            active = false;
        }
        position.x += velocity.x;
        position.y += velocity.y;

        // Check if bullet is out of bounds or hit something to deactivate it

        if (position.x < 1 || position.y < 1 || position.x > GetScreenWidth() || position.y > GetScreenHeight()) // if bullet manages to go out of bounds
        {
            active = false;
        }
    }
}

class Map // class to make amp
{
    Image image;
    Texture2D map;

public:
    Map()
    {
        image = LoadImage("tankNewMap.png");
        map = LoadTextureFromImage(image);
        UnloadImage(image);
    }
    void make()
    {
        DrawTextureV(map, {0, 0}, WHITE);
    }

    ~Map()
    {
        UnloadTexture(map);
    }
};

class WinScreen // class to display win screen
{
    Image image;// Image a data type given by raylib to load images
    Texture2D WS;//texture2d is a data type given by raylib to load images and display
    int win;// to see which tank won

public:
    WinScreen(int w) : win(w)
    {
        if (w == 1) // if tank 1 won load red else blue
        {
            image = LoadImage("redWin.png");
        }
        else
        {
            image = LoadImage("BlueWin.png");
        }

        WS = LoadTextureFromImage(image);
        UnloadImage(image);
    }
    void drawWin()
    {
        DrawTextureV(WS, {0, 0}, WHITE);//draw the screen
    }

    ~WinScreen()
    {
        UnloadTexture(WS);
    }
};

class MainMenu // class to make main menu
{
public:
    Image image;
    Texture texture;
    Font font;

    MainMenu()
    {
        image = LoadImage("gamemenu.png");
        texture = LoadTextureFromImage(image);
        UnloadImage(image);
        font = LoadFontEx("gamefont3.ttf", 100, nullptr, 0);
    }

    ~MainMenu()
    {
        UnloadTexture(texture);
        UnloadFont(font);
    }

    void Draww()
    {
        DrawTextureV(texture, {0, 0}, WHITE);
        DrawTextEx(font, "TankZ", {207, 110}, 110, 0, BLUE);
        DrawTextEx(font, "War", {460, 110}, 110, 0, RED); // draw the main menu screen
    }
};



class Game // main class that runs everything
{
    bool RedBulletActive;
    bool BlueBulletActive; //variable to check if bullet of tank becomes active to play the shoot sound
    char winner;// character that checks if any tank won

    int scoreRed;
    int scoreBlue; // hold past score

    float gameOverTimer; // holds how long win screen has been shown
    const float gameOverDelay = 1.5f; // holds how long winscreen should be shown

    bool ShowHud; // holds wheather 

    MainMenu m; //Instnace of menu

    Tank red = Tank(1); // instancer of red and blue tank
    Tank blue = Tank(2);

    Bullet bullet = Bullet(); // instance of bullet class

    Map map; // instance of map

    WinScreen r = WinScreen(1);// winscreen instances
    WinScreen b = WinScreen(2);
public:
    Game()
    {
        RedBulletActive = false; // has either red or blue bullet just been shot
        BlueBulletActive = false;
        scoreRed = 0; //score counters
        scoreBlue = 0;
        winner = ' ';//Current winner
        gameOverTimer = 0.0f; // Set shown time to 0

        ShowHud = true;
    }//  initial setup

    float getGameOverTimer(){return gameOverTimer;}     //Getter setter for game over timer
    void setGameOverTimer(float OT){gameOverTimer = OT;}

    float getGamOverDelay(){return gameOverDelay;} 

    ~Game() {}

    void Draw() // function that draws frames
    {
        map.make(); // draw map then tanks with current locations
        red.drawTank();
        blue.drawTank();

        if (red.moveTank(blue)) // if the function return true it means bullet was activated
        {
            RedBulletActive = 1; // so activate bullet for red and play shoot in main
        }
        else
        {
            RedBulletActive = 0; // else keep Red bullet check false
        }
        if (blue.moveTank(red)) // same for red
        {
            BlueBulletActive = 1;
        }
        else
        {
            BlueBulletActive = 0;
        }

        red.MoveBullet(blue, red); // invoke move function for both tanks and send reference of themselves and enemy
        blue.MoveBullet(red, blue);

        ScoreBoard(); // print scoreBoard
        checkwinner();//function to check if somebody won
        Reload();//invoke the reload function
    }

    void checkwinner() // function to check if any tank won
    {
        if (red.getwinner())
        {//if red tank wins dont show hud and draw winscreen
            ShowHud = false;
            r.drawWin();
            gameOverTimer += GetFrameTime();//raylib function to check how long winscreen has been shown
            winner = 'r'; // set winner red
        }
        else if (blue.getwinner())
        {   //same for blue
            b.drawWin();
            ShowHud = false;
            gameOverTimer += GetFrameTime();
            winner = 'b';
        }
    }

    void IncrementRedScore() { scoreRed++; }
    void IncrementBlueScore() { scoreBlue++; } // functions increase score

    char getGameWinner() { return winner; } // return who won game

    void Reload() // function to check if both tank have run out of ammo
    {
        if (blue.getBulletsInMag() == 0 && red.getBulletsInMag() == 0)
        {
            blue.setBulletsInMag(5);//to display
            red.setBulletsInMag(5);
            blue.setBulletsUsed(15);//for array
            red.setBulletsUsed(15);
        }
    }

    void ScoreBoard() // function to print hud if ShowHud is true
    {
        if (ShowHud)
        {
            DrawTextEx(m.font, "WIN :", {520, 12}, 50, 0, BLACK);
            DrawTextEx(m.font, TextFormat("%i", scoreBlue), {650, 12}, 50, 0, BLUE);
            DrawTextEx(m.font, "/", {675, 3}, 75, 0, BLACK);
            DrawTextEx(m.font, TextFormat("%i", scoreRed), {710, 12}, 50, 0, RED);

            DrawTextEx(m.font, "BULLETS :", {12, 12}, 50, 0, BLACK);
            DrawTextEx(m.font, TextFormat("%i", blue.getBulletsInMag()), {190, 12}, 50, 0, BLUE);
            DrawTextEx(m.font, "/", {223, 3}, 75, 0, BLACK);
            DrawTextEx(m.font, TextFormat("%i", red.getBulletsInMag()), {250, 12}, 50, 0, RED);
        }
    }

    void setBullets(int b) // function to set bullets of tanks
    {
        red.setBulletsInMag(b);
        red.setBulletsUsed(0);

        blue.setBulletsInMag(b);
        blue.setBulletsUsed(0);
    }

    void resetGame() // function to reset game after round
    {
        setBullets(maxbullets);
        red.setwinner(0);
        blue.setwinner(0);
        red.setPos({700, 750});
        blue.setPos({70, 170});
        ShowHud = true;
    }

    bool getAnyBulletState() // function returns true if any bullet has just been shot
    {

        if (RedBulletActive == true || BlueBulletActive == true)
        {
            return 1;
        }
        return false;
    }
};

int main(void)
{
    const int width = 800;
    const int height = 865;

    InitWindow(width, height, "Tank Game");
    SetTargetFPS(60); // set initial screen size and fps

    RealMusic m;
    Game game;
    MainMenu mainMenu;
    PlayMusicStream(m.gamemusic);


    int menuOption = 0; 
    bool menuActive = true; // show menu or game

    while (!WindowShouldClose()) // while window has not been closed
    {
        UpdateMusicStream(m.gamemusic);
        SetMusicVolume(m.gamemusic, 0.9);
        if (menuActive) // if we have to show menu
        {
            if (IsKeyPressed(KEY_DOWN)) // arrow key down and up to change options and play bullet sound on change
            {
                menuOption++;
                PlaySound(m.bulletsound);
            };
            if (IsKeyPressed(KEY_UP))
            {
                menuOption--;
                PlaySound(m.bulletsound);
            }

            if (menuOption > 1) // so you can keep pressign up and down and loop back to next option
                menuOption = 0;
            if (menuOption < 0)
                menuOption = 1;

            if (IsKeyPressed(KEY_W)) // if arrow key right is pressed select current option
            {
                switch (menuOption)
                {
                case 0:
                    menuActive = false;
                    break;
                case 1: // Exit

                    CloseWindow();
                    return 0;
                }
            }
            
            BeginDrawing();
                ClearBackground(RAYWHITE); // clear background draw menu 
                mainMenu.Draww();
                DrawTextEx(mainMenu.font, menuOption == 0 ? "> " : "", {58, 626}, 100, 2, BLACK);
                DrawTextEx(mainMenu.font, menuOption == 1 ? "> " : "", {450, 626}, 100, 2, BLACK);
            EndDrawing();
        }

        // Game logic
        if (!menuActive)
        {
            BeginDrawing();
                ClearBackground(RAYWHITE);

                if (game.getAnyBulletState()) // if any bullet is fired play shoot shound
                {
                    
                    PlaySound(m.bulletsound);
                }

                if (game.getGameOverTimer() >= game.getGamOverDelay()) // if game has been over for more than 1.5 seconds
                {
                    
                    game.setGameOverTimer(0.0f); // set game over time to 0
                    
                    PlaySound(m.gameover); // play round over sound
                    menuActive = true; // Transition back to main menu
                    
                    game.resetGame(); // reset game
                    
                    

                    if (game.getGameWinner() == 'r') // if red wins increment score and vice versa for blue
                    {
                        PauseMusicStream(m.gamemusic);
                        game.IncrementRedScore();
                    }
                    else
                    {
                        game.IncrementBlueScore();
                    }
                }
                else // if nobody won continue as normal
                {
                    ResumeMusicStream(m.gamemusic);
                    game.Draw(); // Draw game elements
                }
            EndDrawing();
        }
    }
    CloseWindow();
return 0;
}