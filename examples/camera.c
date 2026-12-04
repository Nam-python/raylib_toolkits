#define RAYLIB_TOOLKITS_IMPLEMENTATION
#include "raylib_toolkits.h"

int main(void)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(800, 600, "Window");
    SetTargetFPS(60);
    DisableCursor();

    Camera firstPersonCam = rk_CreateCamera((Vector3){ 0.0f, 1.7f, 5.0f }, (Vector3){ 0.0f, 1.7f, 0.0f }, 60.0f);
    Camera thirdPersonCam = rk_CreateCamera((Vector3){ 4.0f, 2.0f, 4.0f }, (Vector3){ 0.0f, 1.7f, 0.0f }, 60.0f);
    Camera* defaultCam = &firstPersonCam;
    int cameraType = CAMERA_FIRST_PERSON;

    Texture2D texture = LoadTexture("resources/cubicmap_atlas.png");

    rlSetLineWidth(2.0f);

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        if (IsKeyPressed(KEY_ONE)) 
        {
            defaultCam = &firstPersonCam;
            cameraType = CAMERA_FIRST_PERSON;
        }
        if (IsKeyPressed(KEY_TWO)) 
        {
            defaultCam = &thirdPersonCam;
            cameraType = CAMERA_THIRD_PERSON;
        }

        rk_UpdateCamera(defaultCam, 10.0f, dt, cameraType);

        BeginDrawing();
            ClearBackground(RAYWHITE);

            BeginMode3D(*defaultCam);

               // Draw plane
                rk_DrawPlaneTexture(
                    (Vector3){ 0.0f, 0.0f, 0.0f },
                    (Vector2){ 20.0f, 20.0f },
                    texture,
                    WHITE
                );

                // Wall settings
                float wallHeight = 5.0f;
                float wallThickness = 0.5f;
                float wallLength = 20.0f;

                // Front wall (+Z)
                DrawCube(
                    (Vector3){ 0.0f, wallHeight / 2.0f, 10.0f },
                    wallLength, wallHeight, wallThickness,
                    GRAY
                );
                DrawCubeWires(
                    (Vector3){ 0.0f, wallHeight / 2.0f, 10.0f },
                    wallLength, wallHeight, wallThickness,
                    BLACK
                );

                // Back wall (-Z)
                DrawCube(
                    (Vector3){ 0.0f, wallHeight / 2.0f, -10.0f },
                    wallLength, wallHeight, wallThickness,
                    GRAY
                );
                DrawCubeWires(
                    (Vector3){ 0.0f, wallHeight / 2.0f, -10.0f },
                    wallLength, wallHeight, wallThickness,
                    BLACK
                );

                // Left wall (-X)
                DrawCube(
                    (Vector3){ -10.0f, wallHeight / 2.0f, 0.0f },
                    wallThickness, wallHeight, wallLength,
                    GRAY
                );
                DrawCubeWires(
                    (Vector3){ -10.0f, wallHeight / 2.0f, 0.0f },
                    wallThickness, wallHeight, wallLength,
                    BLACK
                );

                // Right wall (+X)
                DrawCube(
                    (Vector3){ 10.0f, wallHeight / 2.0f, 0.0f },
                    wallThickness, wallHeight, wallLength,
                    GRAY
                );
                DrawCubeWires(
                    (Vector3){ 10.0f, wallHeight / 2.0f, 0.0f },
                    wallThickness, wallHeight, wallLength,
                    BLACK
                );

                DrawCapsule((Vector3){firstPersonCam.position.x, 0.0f, firstPersonCam.position.z}, (Vector3){firstPersonCam.position.x, 1.7f, firstPersonCam.position.z}, 0.5f, 10, 10, RED);
                DrawCapsule((Vector3){thirdPersonCam.target.x, 0.0f, thirdPersonCam.target.z}, (Vector3){thirdPersonCam.target.x, 1.7f, thirdPersonCam.target.z}, 0.5f, 10, 10, GREEN);

                rlDrawRenderBatchActive();

                DrawLine3D((Vector3){firstPersonCam.position.x, 1.7f, firstPersonCam.position.z}, Vector3Scale(firstPersonCam.target, 0.5f), MAROON);

            EndMode3D();

            DrawText("Press 1 for First Person Camera (red)", 10, 10, 14, BLACK);
            DrawText("Press 2 for Third Person Camera (green). You can see the line (that is the first person camera's target)", 10, 28, 14, BLACK);

        EndDrawing();
    }

    UnloadTexture(texture);

    CloseWindow();

    return 0;
}