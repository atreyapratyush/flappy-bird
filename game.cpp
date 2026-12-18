#include "raylib.h"

void LoadBackground(Texture2D background, int backgroundWidth, int n, float* backgroundVelocity){
    *backgroundVelocity -= 1.0f;
    if(*backgroundVelocity < -backgroundWidth){
        *backgroundVelocity = 0.0f;
    }
    for(int i=0; i<n; i++){
        DrawTextureEx(background, (Vector2){(288*i)+*backgroundVelocity, 0.0f}, 0.0f, 1.0f, WHITE);
    } 
}


int main(){
// Dimensions
    const int screenHeight = 512;
    const int backgroundWidth = 288;
    const int screenWidth = backgroundWidth*2;
    const int PipeHeight = 320;

    InitWindow(screenWidth, screenHeight, "Game");
    SetTargetFPS(60);

// Textures
    Texture2D bird = LoadTexture("assets/bird.png");
    Texture2D background = LoadTexture("assets/background.png");
    Texture2D pipe = LoadTexture("assets/pipe.png");
    

// Variables for bird movement.
    int max_velo = 10;
    float pos_x = 80;
    float pos_y = screenHeight/2-100;
    float velo_y = 0;
    float acc_y = .5f;
    float backgroundVelocity = 0.0f;
    int max_pipes_possible = (screenWidth-pos_x) / (2*pipe.width);
    int score = -4;


    Vector2 pipe1 = {0, 0};
    Vector2 pipe2 = {0, 0};
    Vector2 pipe3 = {0, 0};
    Vector2 pipe4 = {0, 0};

    while(!IsKeyPressed(KEY_Q)){
    // Drawing Sprites & background
        Vector2 bird_pos = {pos_x, pos_y};
        BeginDrawing();
            ClearBackground(WHITE);
            LoadBackground(background, backgroundWidth, 3, &backgroundVelocity);
            DrawTextureEx(bird, bird_pos, 0, 1, WHITE);


    // Randomly draw pipes
            if(pipe1.x < 0){
                pipe1.x = GetRandomValue(screenWidth, screenWidth*2);
                pipe1.y = pipe.height-GetRandomValue(0,pipe.height-100);
                score++;
            }
            if(pipe2.x < 0){
                pipe2.x = GetRandomValue(screenWidth, screenWidth*2);
                pipe2.y = screenHeight-GetRandomValue(0,pipe.height);
                score++;
            }
            if(pipe3.x < 0){
                pipe3.x = GetRandomValue(pipe1.x + pipe.width*5, screenWidth*2);
                pipe3.y = pipe.height-GetRandomValue(0,pipe.height-100);
                score++;
            }
            if(pipe4.x < 0){
                pipe4.x = GetRandomValue(pipe2.x + pipe.width*5, screenWidth*2);
                pipe4.y = screenHeight-GetRandomValue(0,pipe.height);
                score++;
            }
            pipe1.x -= 3.0f;
            pipe2.x -= 3.0f;
            pipe3.x -= 3.0f;
            pipe4.x -= 3.0f;
            DrawTextureEx(pipe, pipe1, 180.0f, 1.0f, WHITE);
            DrawTextureEx(pipe, pipe2, 0.0f, 1.0f, WHITE);
            DrawTextureEx(pipe, pipe3, 180.0f, 1.0f, WHITE);
            DrawTextureEx(pipe, pipe4, 0.0f, 1.0f, WHITE);
        

    // Fpr Score
            DrawText(TextFormat("Score = %d", score), screenWidth - 200, 0, 20, BLACK);

    // Gravity & Restart Logic       
            if(pos_y > screenHeight){
                while(!IsKeyPressed(KEY_R)){
                    pos_y = 0;
                    velo_y = 2;
                    score = 0;
                    BeginDrawing();
                        ClearBackground(GRAY);
                        DrawText("THE END", 175, 220, 40, BLACK);
                        DrawText("PRESS 'R' TO RESTART", 95, 270, 30, BLACK);
                    EndDrawing();
                }
            }
            else{
                pos_y+=velo_y;
                if (velo_y<max_velo) velo_y+=acc_y;
            }
        



    // Controls
            if(IsKeyPressed(KEY_UP)){
                pos_y -= 100;
                velo_y = 0;
            }

        EndDrawing();
    }
    UnloadTexture(bird);
    UnloadTexture(background);
    UnloadTexture(pipe);

    CloseWindow();
    return 0;
}