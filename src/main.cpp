#include <cfloat>
#include <iomanip>
#include <vector>

#include "Card.h"
#include "raylib.h"
#include "raymath.h"

#undef FLT_MAX
#define FLT_MAX     340282346638528859811704183484516925440.0f

int main(void)
{
    const int screenWidth = 850;
    const int screenHeight = 850;

    InitWindow(screenWidth, screenHeight, "Card");

    Camera camera = { 0 };
    camera.position = (Vector3){ 0.0f, 0.0f, 5.0f };
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    Ray ray = { 0 };

    const std::vector<Card*> cards = {
        new Card("src/resources/Card-PoorKitten.png"),
        new Card("src/resources/Card-SillyKitten.png"),
        new Card("src/resources/Card-ToiletKitten.png"),
        new Card("src/resources/Card-SummerKitten.png"),
        new Card("src/resources/Card-Default.png")
    };

    for (int i = 0; i < cards.size(); i++) {
        cards[i]->SetPosition({1.0f * i, 0});
    }

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_LEFT) && (int)camera.position.x > 0) camera.position.x = camera.target.x -= 1.0f;
        if (IsKeyPressed(KEY_RIGHT) && (int)camera.position.x < cards.size() - 1) camera.position.x = camera.target.x += 1.0f;
        if (IsKeyPressed(KEY_UP)) camera.position.z = Clamp(camera.position.z - 1.0f, 5.0f, 10.0f);
        if (IsKeyPressed(KEY_DOWN)) camera.position.z = Clamp(camera.position.z + 1.0f, 5.0f, 10.0f);

        RayCollision nearest = { 0 };
        nearest.distance = FLT_MAX;
        nearest.hit = false;

        ray = GetScreenToWorldRay(GetMousePosition(), camera);

        for (int i = 0; i < cards.size(); i++) cards[i]->Update(ray, nearest);

        BeginDrawing();
            ClearBackground(BLACK);

            BeginMode3D(camera);
                for (Card* card : cards) card->Draw();
            EndMode3D();

            DrawText("Zoom camera to Up/Down arrows.", 10, screenHeight-60, 20, RAYWHITE);
            DrawText("Move camera to Left/Right arrows.", 10, screenHeight-30, 20, RAYWHITE);

            DrawFPS(10, 10);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}