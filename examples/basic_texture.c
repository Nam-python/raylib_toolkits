#define RAYLIB_TOOLKITS_IMPLEMENTATION
#include "raylib_toolkits.h"

int main(void)
{
    InitWindow(800, 600, "Window");
    SetTargetFPS(60);

    Camera3D camera = {0};
    camera.position = (Vector3){5.0f, 5.0f, 5.0f};
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    camera.target = (Vector3){0.0f, 0.0f, 0.0f};
    camera.up = (Vector3){0.0f, 1.0f, 0.0f};

    Texture2D texture = LoadTexture("resources/cubicmap_atlas.png");

    float angle = 0.0f;
    Vector3 axis = (Vector3){1, 1, 0};

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        angle += 20.0f * dt;

        BeginDrawing();
            ClearBackground(RAYWHITE);

            BeginMode3D(camera);

                rk_DrawPlaneTexture(Vector3Zero(), (Vector2){10.0f, 10.0f}, texture, WHITE);

                rk_DrawCubeTexture((Vector3){0.0f, 0.5f, 0.0f}, 1.0f, 1.0f, 1.0f, texture, WHITE);
                rk_DrawCubeTexturePro((Vector3){2.0f, 0.5f, 0.0f}, 1.0f, 1.0f, 1.0f, axis, angle,
                    texture, (Rectangle){0.0f, 0.0f, (float)texture.width*0.5f, -(float)texture.height*0.5f},
                    RED);

            EndMode3D();

            DrawText("These are texture cubes!", 10, 10, 20, BLACK);

        EndDrawing();
    }

    UnloadTexture(texture);

    CloseWindow();

    return 0;
}