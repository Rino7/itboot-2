#include "raylib.h"
#include <stdbool.h>

int main(void)
{
    //画面サイズ
    const int screenWidth = 1000;
    const int screenHeight = 700;

    //ウィンドウ初期化
    InitWindow(screenWidth, screenHeight, "Desk Shadow Test");
    SetTargetFPS(60);

    //プレイヤー位置・サイズ
    float playerX = 120;
    int playerY = 450;
    int playerSize = 36;

    //ジャンプ・重力
    int speedY = 0;
    int gravity = 1;
    bool onGround = true;
    int floorY = 500;

    //オブジェクトの情報　配列で管理
    float objectX[4] = {300, 550, 800, 1050};
    int objectW[4] = {90, 110, 80, 100};
    int objectH[4] = {90, 120, 70, 100};

    //光にあたっている時間
    float lightTimer = 0.0f;
    float maxLightTime = 3.0f;
    bool gameOver = false;

    //スコア・難易度
    float score = 0.0f;
    float scrollSpeed = 1.5f;
    float playerSpeed = 5.0f;

    while (!WindowShouldClose())
    {
        //ゲーム進行中

        if (!gameOver)
        {
            //左右移動
            if (IsKeyDown(KEY_RIGHT)) playerX += playerSpeed;
            if (IsKeyDown(KEY_LEFT)) playerX -= playerSpeed;

            //ジャンプ
            if (IsKeyPressed(KEY_UP) && onGround)
            {
                speedY = -15;
                onGround = false;
            }

            //重力
            speedY += gravity;
            playerY += speedY;

            //地面との当たり判定
            if (playerY + playerSize >= floorY)
            {
                playerY = floorY - playerSize;
                speedY = 0;
                onGround = true;
            }

            //横スクロール
            for (int i = 0; i < 4; i++)
            {
                objectX[i] -= scrollSpeed;

                //画面外に出たら右側に再配置
                if (objectX[i] + objectW[i] < 0)
                {
                    int prev = (i == 0) ? 3 : i - 1;

                    //間隔
                    int gap = GetRandomValue(200, 350);

                    objectX[i] = objectX[prev] + objectW[prev] + gap;
                    
                    //サイズをランダム変更
                    objectW[i] = GetRandomValue(60, 130);
                    objectH[i] = GetRandomValue(60, 140);
                }
            }
        }

        // 影の上にいるか判定
    
        bool inShadow = false; //影フラグ

        float footX = playerX + playerSize / 2;

        for (int i = 0; i < 4; i++)
        {
            int shadowW = objectW[i];

            float sx = objectX[i] + objectW[i] / 2 - shadowW / 2;

            //影にいるか判定
            if (footX >= sx && footX <= sx + shadowW)
            {
                inShadow = true;
            }
        }

        //光バーの処理

        if (!gameOver)
        {
            //時間経過スコア
            score += GetFrameTime();
            scrollSpeed = 1.5f + score * 0.08f;

            //スピード増加
            if (scrollSpeed > 10.0f)
            {
                scrollSpeed = 10.0f;
            }
            
            //プレイヤースピード増加
            playerSpeed = 5.0f + score * 0.05f;

            if (playerSpeed > 8.0f)
            {
                playerSpeed = 8.0f;

            }

            //影の外にいるとダメージ
            if (!inShadow)
            {
                lightTimer += GetFrameTime();
            }
            //影に戻ると回復
            else
            {
                lightTimer -= GetFrameTime();
                if (lightTimer < 0.0f)
                {
                    lightTimer = 0.0f;
                }
            }

            //ゲームオーバー
            if (lightTimer >= maxLightTime)
            {
                gameOver = true;
            }
        }

        //描画処理

        BeginDrawing();
        ClearBackground(RAYWHITE);

        // 背景
        DrawRectangle(0, 0, screenWidth, screenHeight, (Color){240, 240, 240, 255});

        // 机
        DrawRectangle(0, 390, screenWidth, screenHeight, BROWN);

        // オブジェクト・影
        for (int i = 0; i < 4; i++)
        {
            int objectY = floorY - objectH[i];
            int shadowW = objectW[i];
            int shadowH = objectH[i] - 10;
            float shadowX = objectX[i] + objectW[i] / 2 - shadowW / 2;
            int shadowY = objectY + objectH[i];

            DrawRectangle((int)objectX[i], objectY, objectW[i], objectH[i], RED);
            DrawRectangle((int)shadowX, shadowY, shadowW, shadowH, BLACK);
        }

        // プレイヤー
        DrawRectangle((int)playerX, playerY + 20, playerSize, playerSize, BLUE);

        // UI
        DrawText("LEFT/RIGHT: Move", 20, 20, 20, BLACK);
        DrawText("UP: Jump", 20, 50, 20, BLACK);
        DrawText(TextFormat("SCORE: %.1f", score), 20, 80, 20, BLACK);

        //光バー
        int barWidth = 220;
        int barHeight = 20;
        int barX = screenWidth / 2 - barWidth / 2;
        int barY = 150;

        DrawText("LIGHT TIME", barX + 40, barY - 25, 20, BLACK);
        DrawRectangle(barX, barY, barWidth, barHeight, LIGHTGRAY);
        DrawRectangle(barX, barY, (int)(barWidth * (lightTimer / maxLightTime)), barHeight, RED);
        
        //状態表示
        if (!inShadow)
        {
            DrawText("LIGHT!", 780, 30, 30, RED);
        }
        else
        {
            DrawText("SHADOW", 760, 30, 30, DARKBLUE);
        }

        //ゲームオーバー表示
        if (gameOver)
        {
            DrawText("GAME OVER", 360, 180, 50, RED);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}