#include <iostream>
#include <raylib.h>

using namespace std;

const int tankSPEED = 3;
const int bulletSPEED = 9;
const int maxbullets = 20;

class RealMusic
{
public:
    Sound bulletsound,gameover;
    Music gamemusic; 
public:
    RealMusic()
    {
        InitAudioDevice();
        gamemusic = LoadMusicStream("musicfile.mp3");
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

class Tank;
float getPosX(Tank &otherTank);
float getPosY(Tank &otherTank);
class Bullet;

Color gray = {29, 29, 23, 255};

class Rectangles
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

public:
    
    bool isOccupied(Vector2 pos, int direction) // for bullet
    { // 1.W    2.A    3.S    4.D
        bool flag;
        for (int i = 0; i < 21; i++)
        {
            flag = CheckCollisionPointRec(pos, arr[i]);
            if (flag == true)
            {
                break;
            }
        }
        return flag;
    }

    bool isOccupied(Vector2 pos, int direction,Tank &otherTank)//over loaded for tank
    { // 1.W    2.A    3.S    4.D
        bool flag;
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
            flag = CheckCollisionPointRec(pos, arr[i]) || (CheckCollisionPointRec(pos,{getPosX(otherTank)-25,getPosY(otherTank)-25,50,50}));
            if (flag == true)
            {
                break;
            }
        }
        return flag;
    }
};

class Bullet : public Rectangles
{
private:
    Vector2 position; // position of bullets
    Vector2 velocity; // speed /velocity
    Rectangle Hitbox;
    bool active; // to active the bullet with signal
    friend class Tank;

public:
    Bullet() { active = false; }

    void activate(Vector2 startPos, Vector2 vel)
    {
        position = startPos;
        active = true;
        cout << "true  ";
        velocity = vel;
    }

    void drawBullet()
    {
        if (active)
        {
            DrawCircleV(position, 3, WHITE);
        }
    }

    void setactive(bool active) { this->active = active; }
    bool getactive() { return active; }

    ~Bullet(){}

    void update(Tank &tank,Tank &ThatShot); // declaration
};

class Tank : public Rectangles
{
private:
    Vector2 position;
    Texture2D texture;
    Image tankImage;

    double rotation;
    int direction;
    bool Gamewinner;
    int tankType;
    bool up, down, left, right, shoot;

    Bullet *bullet;
    int bulletcount;
    friend class Bullet;

public:
    int redbullets;
    int bluebullets;

    Tank(int t = 0) : tankType(t)
    {
        if (tankType == 1)
        {
            tankImage = LoadImage("newRed1.png"); // loading tanks images
            position.x = 700;
            position.y = 750;
            redbullets = 20;
        }
        else
        {
            tankImage = LoadImage("newBlue1.png");
            position.x = 70;
            position.y = 170;
            bluebullets = 20;
        }

        texture = LoadTextureFromImage(tankImage);
        UnloadImage(tankImage);

        rotation = 0.0;
        bulletcount = 0;
        Gamewinner = false;
        bullet = new Bullet[maxbullets];
    }

    void setB(int b)
    {
        redbullets = b;
        bluebullets = b;
    }
    void setbulletcount(int x){bulletcount = x;}
    int getbulletcount() { return bulletcount; }

    void setwinner(bool w) { Gamewinner = w; }
    bool getwinner() { return Gamewinner; }

    void drawTank()
    {
        DrawTexturePro(texture, Rectangle{0, 0, (float)texture.width, (float)texture.height}, Rectangle{position.x, position.y, (float)texture.width, (float)texture.height}, Vector2{(float)texture.width / 2, (float)texture.height / 2}, rotation, WHITE);
    }
    friend float getPosX(Tank &t){return t.position.x;}
    friend float getPosY(Tank &t){return t.position.y;}

    bool moveTank(Tank &otherTank){
    
        if (!Gamewinner)
        {
            
        if (tankType == 1)
        {
            // Red Tank controls
            up = IsKeyDown(KEY_W) && !IsKeyDown(KEY_S) && !IsKeyDown(KEY_A) && !IsKeyDown(KEY_D) && !isOccupied(position, 1,otherTank);
            left = IsKeyDown(KEY_A) && !IsKeyDown(KEY_S) && !IsKeyDown(KEY_W) && !IsKeyDown(KEY_D) && !isOccupied(position, 2,otherTank);
            down = IsKeyDown(KEY_S) && !IsKeyDown(KEY_A) && !IsKeyDown(KEY_W) && !IsKeyDown(KEY_D) && !isOccupied(position, 3,otherTank);
            right = IsKeyDown(KEY_D) && !IsKeyDown(KEY_S) && !IsKeyDown(KEY_W) && !IsKeyDown(KEY_A) && !isOccupied(position, 4,otherTank);
            shoot = IsKeyPressed(KEY_SPACE);
            if (shoot)
            {

                if (redbullets > 0)
                {
                    redbullets--;

                    //    bullet colors can be changed as blue shoot blue bullet
                }
            }
        }
        else if (tankType == 2)
        {
            // Blue Tank controls
            up = IsKeyDown(KEY_UP) && !IsKeyDown(KEY_DOWN) && !IsKeyDown(KEY_LEFT) && !IsKeyDown(KEY_RIGHT) && !isOccupied(position, 1,otherTank);
            left = IsKeyDown(KEY_LEFT) && !IsKeyDown(KEY_DOWN) && !IsKeyDown(KEY_UP) && !IsKeyDown(KEY_RIGHT) && !isOccupied(position, 2,otherTank);
            down = IsKeyDown(KEY_DOWN) && !IsKeyDown(KEY_LEFT) && !IsKeyDown(KEY_UP) && !IsKeyDown(KEY_RIGHT) && !isOccupied(position, 3,otherTank);
            right = IsKeyDown(KEY_RIGHT) && !IsKeyDown(KEY_DOWN) && !IsKeyDown(KEY_UP) && !IsKeyDown(KEY_LEFT) && !isOccupied(position, 4,otherTank);
            shoot = IsKeyPressed(KEY_ENTER);
            if (shoot)
            {
                if (bluebullets > 0)
                {
                    bluebullets--;
                }
            }
        }

        if (up)
        {
            direction = 1;
            position.y -= tankSPEED;
            rotation = 0.0;
        }

        if (left)
        {
            direction = 2;
            position.x -= tankSPEED;
            rotation = 270.0;
        }

        if (down)
        {
            direction = 3;
            position.y += tankSPEED;
            rotation = 180.0;
        }

        if (right)
        {
            direction = 4;
            position.x += tankSPEED;
            rotation = 90.0;
        }

        if (shoot && bulletcount < maxbullets)
        {

            // Red tank shoots only when the space bar is pressed

            Vector2 bulletVelocity;
            if (direction == 1) // Up
                bulletVelocity = {0, -bulletSPEED};
            else if (direction == 2) // Left
                bulletVelocity = {-bulletSPEED, 0};
            else if (direction == 3) // Down
                bulletVelocity = {0, bulletSPEED};
            else if (direction == 4) // Right
                bulletVelocity = {bulletSPEED, 0};
            bullet[bulletcount].activate(position, bulletVelocity);
            ++bulletcount;
            return true;
            // Blue tank shoots only when the enter key is pressed
        }
        
    }
    return false;
            
}
        

void setBC(int b)
    {
        bulletcount = b;
    }

    void setPos(Vector2 v)
    {
        position = v;
    }

    void MoveBullet(Tank &t,Tank &Thatshot)
    {
        for (int i = 0; i < bulletcount; i++)
        {
            bullet[i].drawBullet();
            bullet[i].update(t,Thatshot);
        }
    }

    ~Tank()
    {
        UnloadTexture(texture);
        delete[] bullet;
    }
};

void Bullet::update(Tank &tank,Tank &ThatShot)
{
    Hitbox = {tank.position.x - 25, tank.position.y - 25, 50, 50};
    if (active)
    {
        if (CheckCollisionPointRec(position, Hitbox))
        {
            ThatShot.setwinner(true);
            ThatShot.position.x = 900;
            ThatShot.position.y = 900;
            position.x = -5;
            position.y = -5;
        }

        if (isOccupied(position, 0))
        {
            active = false;
        }
        position.x += velocity.x;
        position.y += velocity.y;

        // Check if bullet is out of bounds or hit something to deactivate it
        // if (position.x < 0 || position.y < 0 || position.x > GetScreenHeight() || position.y > GetScreenWidth()) {
        if (position.x < 1 || position.y < 1 || position.x > GetScreenWidth() || position.y > GetScreenHeight())
        {
            active = false;
        }
    }
}

class Map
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

class WinScreen
{
    Image image;
    Texture2D WS;
    int win;

public:
    WinScreen(int w) : win(w)
    {
        if (w == 1)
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
        DrawTextureV(WS, {0, 0}, WHITE);
    }

    ~WinScreen()
    {
        UnloadTexture(WS);
    }
};

class MainMenu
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
        // font = LoadFont("gamefont.ttf");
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
        DrawTextEx(font, "War", {460, 110}, 110, 0, RED);
    }
};

class Game
{
    bool RedBulletActiveGlobal;
    bool BlueBulletActiveGlobal;
    char winner;
public:
    int scoreRed;
    int scoreBlue;
    Game()
    {
        RedBulletActiveGlobal = false;
        BlueBulletActiveGlobal = false;
        scoreRed = 0;
        scoreBlue = 0;
        winner = ' ';
    }
    ~Game(){}
    float gameOverTimer = 0.0f;
    const float gameOverDelay = 1.5f;

    bool ShowHud = true;

    MainMenu m = MainMenu();
    
    Tank red = Tank(1);
    Tank blue = Tank(2);

    Bullet bullet = Bullet();
    
    Map map;
    
    WinScreen r = WinScreen(1);
    WinScreen b = WinScreen(2);

    void Draw()
    {
        map.make();
        red.drawTank();
        blue.drawTank();

        if (red.moveTank(blue))
        {
            RedBulletActiveGlobal = 1;
        }
        else
        {
            RedBulletActiveGlobal = 0;
        }
        if (blue.moveTank(red))
        {
            BlueBulletActiveGlobal = 1;
        }
        else
        {
            BlueBulletActiveGlobal = 0;
        }

        red.MoveBullet(blue,red);
        blue.MoveBullet(red,blue);

        ScoreBoard();
        checkwinner();
        Reload();
    }

    void checkwinner()
    {
        if (red.getwinner())
        {

            ShowHud = false;
            r.drawWin();
            gameOverTimer += GetFrameTime();
            winner='r';

            // DrawRectangle(0,0,850,100,WHITE);
            // DrawTextEx(m.font, "Press Any Key To Continue ", {80, 400}, 70, 0, WHITE);

        }
        else if (blue.getwinner())
        {
            // DrawRectangle(0,0,800,865,BLACK);
            // DrawTextEx(m.font, "Press Any Key To Continue ", {80, 400}, 70, 0, WHITE);
            b.drawWin();
            ShowHud = false;
            gameOverTimer += GetFrameTime();
            winner='b';
        }
    }
    void IncrementRedScore(){scoreRed++;}
    void IncrementBlueScore(){scoreBlue++;}

    char getGameWinner(){return winner;}

    void Reload(){

        if (blue.bluebullets == 0 && red.redbullets == 0)
        {
            blue.bluebullets = 5;
            red.redbullets = 5;
            blue.setbulletcount(15);
            red.setbulletcount(15);
            
        }
        
    }

    void ScoreBoard()
    {
        if (ShowHud)
        {
            DrawTextEx(m.font, "WIN :", {520, 12}, 50, 0, BLACK);
            DrawTextEx(m.font, TextFormat("%i", scoreBlue), {650, 12}, 50, 0, BLUE);
            DrawTextEx(m.font, "/", {683, 3}, 75, 0, BLACK);
            DrawTextEx(m.font, TextFormat("%i", scoreRed), {710, 12}, 50, 0, RED);

            DrawTextEx(m.font, "BULLETS :", {12, 12}, 50, 0, BLACK);
            DrawTextEx(m.font, TextFormat("%i", blue.bluebullets), {190, 12}, 50, 0, BLUE);
            DrawTextEx(m.font, "/", {223, 3}, 75, 0, BLACK);
            DrawTextEx(m.font, TextFormat("%i", red.redbullets), {250, 12}, 50, 0, RED);
        }
    }
    void setBullets(int b)
    {
        red.setB(b);
        red.setBC(0);

        blue.setB(b);
        blue.setBC(0);
    }

    void resetGame()
    {
        setBullets(20);
        red.setwinner(0);
        blue.setwinner(0);
        red.setPos({700, 750});
        blue.setPos({70, 170});
        ShowHud = true;
    }
    bool getAnyBulletState()
    {

        if (RedBulletActiveGlobal == true || BlueBulletActiveGlobal == true)
        {
            return 1;
        }
        return false;
    }
};

// // should add credit screen in the end

int main(void)
{
    const int width = 800;
    const int height = 865;

    InitWindow(width, height, "Tank");
    SetTargetFPS(60);
    RealMusic m;
    Game game;
    MainMenu mainMenu;

     PlayMusicStream(m.gamemusic);
    int menuOption = 0;
    bool menuActive = true;

    while (!WindowShouldClose())
    {
        UpdateMusicStream(m.gamemusic);
        // Main menu logic
        if (menuActive)
        {
            if (IsKeyPressed(KEY_DOWN))
            {
                menuOption++;
                PlaySound(m.bulletsound);
            };
            if (IsKeyPressed(KEY_UP))
            {
                menuOption--;
                PlaySound(m.bulletsound);
            }

            if (menuOption > 1)
                menuOption = 0;
            if (menuOption < 0)
                menuOption = 1;

            if (IsKeyPressed(KEY_RIGHT))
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
        }

        // Game logic
        if (!menuActive)
        {
            BeginDrawing();
            ClearBackground(RAYWHITE);

            if (game.getAnyBulletState())
            {
                PlaySound(m.bulletsound);
            }
            if (game.gameOverTimer >= game.gameOverDelay)
            {
                game.gameOverTimer = 0.0f;
                PlaySound(m.gameover);
                menuActive = true; // Transition back to main menu
                game.resetGame();
                
                if(game.getGameWinner() == 'r'){ game.IncrementRedScore();}
                else{  game.IncrementBlueScore(); }
            }
            else
            {
                game.Draw(); // Draw game elements
            }

            EndDrawing();
        }
        else
        {
            // Draw menu when active
            BeginDrawing();
            ClearBackground(RAYWHITE);
            mainMenu.Draww();
            DrawTextEx(mainMenu.font, menuOption == 0 ? "> " : "", {58, 626}, 100, 2, BLACK);
            DrawTextEx(mainMenu.font, menuOption == 1 ? "> " : "", {450, 626}, 100, 2, BLACK);

            EndDrawing();
        }
    }
    CloseWindow();
return 0;
}