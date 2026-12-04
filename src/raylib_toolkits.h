#ifndef RAYLIB_TOOLKITS_H
#define RAYLIB_TOOLKITS_H

#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"

#if defined(__cplusplus)
extern "C"
{
#endif

typedef struct rk_CameraMovementInput
{
    int forwardKey;
    int backwardKey;
    int rightKey;
    int leftKey;
    int jumpKey;

} rk_CameraMovementInput; // Structure to hold camera movement input keys customization

typedef struct rk_CameraSpeedSettings
{
    float forwardSpeed;
    float backwardSpeed;
    float rightSpeed;
    float leftSpeed;

} rk_CameraSpeedSettings; // Structure to hold camera speed settings

// Basic cube drawing functions
void rk_DrawCubePro(Vector3 position, float width, float height, float length, Vector3 rotationAxis, float rotationAngle, Color color);         // Draw cube with rotation
void rk_DrawCubeProV(Vector3 position, Vector3 size, Vector3 rotationAxis, float rotationAngle, Color color);                                   // Draw cube with rotation (Vector version)
void rk_DrawCubeWiresPro(Vector3 position, float width, float height, float length, Vector3 rotationAxis, float rotationAngle, Color color);    // Draw wires cube with rotation
void rk_DrawCubeWiresProV(Vector3 position, Vector3 size, Vector3 rotationAxis, float rotationAngle, Color color);                              // Draw wires cube with rotation (Vector version)
void rk_DrawCubeTexture(Vector3 position, float width, float height, float length, Texture2D texture, Color tint);      // Draw cube with texture
void rk_DrawCubeTextureV(Vector3 position, Vector3 size, Texture2D texture, Color tint);                                // Draw cube with texture (Vector version)
void rk_DrawCubeTextureRec(Vector3 position, float width, float height, float length, Texture2D texture, Rectangle src, Color tint); // Draw cube with texture and can set the src
void rk_DrawCubeTextureRecV(Vector3 position, Vector3 size, Rectangle src, Texture2D texture, Color tint); // Draw cube with texture and can set the src (Vector version)
void rk_DrawCubeTexturePro(Vector3 position, float width, float height, float length, Vector3 rotationAxis, float rotationAngle, Texture2D texture, Rectangle src, Color tint); // Draw rotation cube with texture and can set the src
void rk_DrawCubeTextureProV(Vector3 position, Vector3 size, Vector3 rotationAxis, float rotationAngle, Texture2D texture, Rectangle src, Color tint); // Draw rotation cube with texture and can set the src (Vector version)

// Basic plane drawing functions
void rk_DrawPlanePro(Vector3 position, Vector2 size, Vector3 rotationAxis, float rotationAngle, Color color);           // Draw plane with rotation
void rk_DrawPlaneTexture(Vector3 position, Vector2 size, Texture2D texture, Color tint);                                // Draw plane with texture
void rk_DrawPlaneTextureRec(Vector3 position, Vector2 size, Texture2D texture, Rectangle src, Color tint);              // Draw plane with texture and can set the src
void rk_DrawPlaneTexturePro(Vector3 position, Vector2 size, Vector3 rotationAxis, float rotationAngle, Texture2D texture, Rectangle src, Color tint); // Draw rotation plane with texture and can set the src

// Basic line drawing functions
void rk_DrawGridPro(Vector3 position, int slices, float spacing, Vector3 rotationAxis, float rotationAngle, Vector3 scaling, Color color); // Draw grid pro
void rk_DrawRayWithLength(Ray ray, float length, Color color);           // Draw ray with length

// Basic camera functions. NOTE: if you choose CAMERA_THIRD_PERSON, then the camera's target will be camera's position and camera's position will become the view of position.  
Camera rk_CreateCamera(Vector3 position, Vector3 target, float fovy); // Create a camera with position, target and fovy
Vector3 rk_GetCameraForward(Camera camera); // Get the forward vector of the camera
Vector3 rk_GetCameraUp(Camera camera); // Get the up vector of the camera
Vector3 rk_GetCameraRight(Camera camera); // Get the right vector of the camera
void rk_CameraMoveForward(Camera *camera, float distance, bool moveInWorldPlane); // Move the camera forward
void rk_CameraMoveUp(Camera *camera, float distance); // Move the camera up
void rk_CameraMoveRight(Camera *camera, float distance, bool moveInWorldPlane); // Move the camera right
void rk_CameraYaw(Camera *camera, float angle, bool rotateAroundTarget); // Rotate the camera around the up vector
void rk_CameraPitch(Camera *camera, float angle, bool lockView, bool rotateAroundTarget, bool rotateUp); // Rotate the camera around the right vector
void rk_CameraRoll(Camera *camera, float angle); // Rotate the camera around the forward vector
void rk_UpdateCamera(Camera* camera, float distance, float dt, int mode); // Update camera basic
void rk_UpdateCameraWithInput(Camera* camera, float distance, float dt, int mode, rk_CameraMovementInput input); // Update camera with custom input
void rk_UpdateCameraPro(Camera* camera, rk_CameraSpeedSettings speedSettings, float mouseSensitivity, float dt, int mode, rk_CameraMovementInput input); // Update camera pro

// rlgl pseudo-OpenGL wrapper functions (static inline) for convenience

static inline void rk_Begin(int mode) // Begin drawing primitives (this function is just rlBegin)
{
    rlBegin(mode);
}

static inline void rk_End(void) // End drawing primitives (this function is just rlEnd)
{
    rlEnd();
}

static inline void rk_Vertex3D(Vector3 vertex) // Put a 3d vertex
{
    rlVertex3f(vertex.x, vertex.y, vertex.z);
}

static inline void rk_Vertex2DI(int x, int y) // Put a 2d integer typed vertex
{
    rlVertex2i(x, y);
}

static inline void rk_Vertex2DF(Vector2 vertex) // Put a 2d float typed (Vector2) vertex
{
    rlVertex2f(vertex.x, vertex.y);
}

static inline void rk_Color(Color color) // Set color
{
    rlColor4ub(color.r, color.g, color.b, color.a);
}

static inline void rk_NormalizedColor(Vector4 color) // Set normalized color
{
    rlColor4f(color.x, color.y, color.z, color.w);
}

static inline void rk_NormalizedVector3Color(Vector3 color) // Set normalized Vector3 typed color
{
    rlColor3f(color.x, color.y, color.z);
}

static inline void rk_Normal(Vector3 normal) // Set normal
{
    rlNormal3f(normal.x, normal.y, normal.z);
}

static inline void rk_TexCoord(Vector2 texCoord) // Set texture coordinate
{
    rlTexCoord2f(texCoord.x, texCoord.y);
}

static inline void rk_PushMatrix(void) // Push matrix (this function is just rlPushMatrix)
{
    rlPushMatrix();
}

static inline void rk_PopMatrix(void) // Pop matrix (this function is just rlPopMatrix)
{
    rlPopMatrix();
}

static inline void rk_Translate(Vector3 translation) // Translate matrix and multiply it with the current matrix
{
    rlTranslatef(translation.x, translation.y, translation.z);
}

static inline void rk_Rotate(Vector3 axis, float angle) // Rotate matrix and multiply it with the current matrix
{
    rlRotatef(angle, axis.x, axis.y, axis.z);
}

static inline void rk_Scale(Vector3 scaling) // Scale matrix and multiply it with the current matrix
{
    rlScalef(scaling.x, scaling.y, scaling.z);
}

static inline void rk_MultMatrix(Matrix matrix) // Multiply the another matrix with the current matrix
{
    rlMultMatrixf(MatrixToFloat(matrix));
}

static inline void rk_Viewport(Rectangle viewport) // Set the viewport area
{
    rlViewport((int)viewport.x, (int)viewport.y, (int)viewport.width, (int)viewport.height);
}

#ifdef RAYLIB_TOOLKITS_IMPLEMENTATION

void rk_DrawCubePro(Vector3 position, float width, float height, float length, Vector3 rotationAxis, float rotationAngle, Color color)
{
    rk_PushMatrix();
    rk_Translate(position);
    rk_Rotate(rotationAxis, rotationAngle);
    
    DrawCube(Vector3Zero(), width, height, length, color);

    rk_PopMatrix();
}

void rk_DrawCubeProV(Vector3 position, Vector3 size, Vector3 rotationAxis, float rotationAngle, Color color)
{
    rk_DrawCubePro(position, size.x, size.y, size.z, rotationAxis, rotationAngle, color);
}

void rk_DrawCubeWiresPro(Vector3 position, float width, float height, float length, Vector3 rotationAxis, float rotationAngle, Color color)
{
    rlPushMatrix();
    rlTranslatef(position.x, position.y, position.z);
    rlRotatef(rotationAngle, rotationAxis.x, rotationAxis.y, rotationAxis.z);
    
    DrawCubeWires(Vector3Zero(), width, height, length, color);

    rlPopMatrix();
}

void rk_DrawCubeWiresProV(Vector3 position, Vector3 size, Vector3 rotationAxis, float rotationAngle, Color color)
{
    rk_DrawCubeWiresPro(position, size.x, size.y, size.z, rotationAxis, rotationAngle, color);
}   

void rk_DrawCubeTexture(Vector3 position, float width, float height, float length, Texture2D texture, Color tint)
{
    rk_DrawCubeTextureProV(position, CLITERAL(Vector3){width, height, length}, Vector3Zero(), 0.0f, texture, CLITERAL(Rectangle){0.0f, 0.0f, (float)texture.width, -(float)texture.height}, tint);
}
void rk_DrawCubeTextureV(Vector3 position, Vector3 size, Texture2D texture, Color tint)
{
    rk_DrawCubeTextureProV(position, size, Vector3Zero(), 0.0f, texture, CLITERAL(Rectangle){0.0f, 0.0f, (float)texture.width, -(float)texture.height}, tint);
}
void rk_DrawCubeTextureRec(Vector3 position, float width, float height, float length, Texture2D texture, Rectangle src, Color tint)
{
    rk_DrawCubeTextureProV(position, CLITERAL(Vector3){width, height, length}, Vector3Zero(), 0.0f, texture, src, tint);
}
void rk_DrawCubeTextureRecV(Vector3 position, Vector3 size, Rectangle src, Texture2D texture, Color tint)
{
    rk_DrawCubeTextureProV(position, size, Vector3Zero(), 0.0f, texture, src, tint);
}
void rk_DrawCubeTexturePro(Vector3 position, float width, float height, float length, Vector3 rotationAxis, float rotationAngle, Texture2D texture, Rectangle src, Color tint)
{
    rk_DrawCubeTextureProV(position, CLITERAL(Vector3){width, height, length}, rotationAxis, rotationAngle, texture, src, tint);
}
void rk_DrawCubeTextureProV(Vector3 position, Vector3 size, Vector3 rotationAxis, float rotationAngle, Texture2D texture, Rectangle src, Color tint)
{
    if (texture.id == 0) return; // Avoid drawing if texture is not loaded
    float x = size.x * 0.5f;
    float y = size.y * 0.5f;
    float z = size.z * 0.5f;

    float u0 = src.x / texture.width;
    float v0 = src.y / texture.height;
    float u1 = (src.x + src.width) / texture.width;
    float v1 = (src.y + src.height) / texture.height;

    rk_PushMatrix();

        rk_Translate(position);
        rk_Rotate(rotationAxis, rotationAngle);

        rlSetTexture(texture.id);

        rk_Begin(RL_QUADS);

            rk_Color(tint);

            rk_Normal(CLITERAL(Vector3){ 0, 0, 1 });
            rk_TexCoord(CLITERAL(Vector2){ u0, v0 }); rk_Vertex3D(CLITERAL(Vector3){ -x, -y, z });
            rk_TexCoord(CLITERAL(Vector2){ u1, v0 }); rk_Vertex3D(CLITERAL(Vector3){ x, -y, z });
            rk_TexCoord(CLITERAL(Vector2){ u1, v1 }); rk_Vertex3D(CLITERAL(Vector3){ x, y, z });
            rk_TexCoord(CLITERAL(Vector2){ u0, v1 }); rk_Vertex3D(CLITERAL(Vector3){ -x, y, z });

            rk_Normal(CLITERAL(Vector3){ 0, 0, -1 });
            rk_TexCoord(CLITERAL(Vector2){ u0, v0 }); rk_Vertex3D(CLITERAL(Vector3){ x, -y, -z });
            rk_TexCoord(CLITERAL(Vector2){ u1, v0 }); rk_Vertex3D(CLITERAL(Vector3){ -x, -y, -z });
            rk_TexCoord(CLITERAL(Vector2){ u1, v1 }); rk_Vertex3D(CLITERAL(Vector3){ -x, y, -z });
            rk_TexCoord(CLITERAL(Vector2){ u0, v1 }); rk_Vertex3D(CLITERAL(Vector3){ x, y, -z });

            rk_Normal(CLITERAL(Vector3){ 1, 0, 0 });
            rk_TexCoord(CLITERAL(Vector2){ u0, v0 }); rk_Vertex3D(CLITERAL(Vector3){ x, -y, z });
            rk_TexCoord(CLITERAL(Vector2){ u1, v0 }); rk_Vertex3D(CLITERAL(Vector3){ x, -y, -z });
            rk_TexCoord(CLITERAL(Vector2){ u1, v1 }); rk_Vertex3D(CLITERAL(Vector3){ x, y, -z });
            rk_TexCoord(CLITERAL(Vector2){ u0, v1 }); rk_Vertex3D(CLITERAL(Vector3){ x, y, z });

            rk_Normal(CLITERAL(Vector3){ -1, 0, 0 });
            rk_TexCoord(CLITERAL(Vector2){ u0, v0 }); rk_Vertex3D(CLITERAL(Vector3){ -x, -y, -z });
            rk_TexCoord(CLITERAL(Vector2){ u1, v0 }); rk_Vertex3D(CLITERAL(Vector3){ -x, -y, z });
            rk_TexCoord(CLITERAL(Vector2){ u1, v1 }); rk_Vertex3D(CLITERAL(Vector3){ -x, y, z });
            rk_TexCoord(CLITERAL(Vector2){ u0, v1 }); rk_Vertex3D(CLITERAL(Vector3){ -x, y, -z });

            rk_Normal(CLITERAL(Vector3){ 0, 1, 0 });
            rk_TexCoord(CLITERAL(Vector2){ u0, v0 }); rk_Vertex3D(CLITERAL(Vector3){ -x, y, z });
            rk_TexCoord(CLITERAL(Vector2){ u1, v0 }); rk_Vertex3D(CLITERAL(Vector3){ x, y, z });
            rk_TexCoord(CLITERAL(Vector2){ u1, v1 }); rk_Vertex3D(CLITERAL(Vector3){ x, y, -z });
            rk_TexCoord(CLITERAL(Vector2){ u0, v1 }); rk_Vertex3D(CLITERAL(Vector3){ -x, y, -z });

            rk_Normal(CLITERAL(Vector3){ 0, -1, 0 });
            rk_TexCoord(CLITERAL(Vector2){ u0, v0 }); rk_Vertex3D(CLITERAL(Vector3){ -x, -y, -z });
            rk_TexCoord(CLITERAL(Vector2){ u1, v0 }); rk_Vertex3D(CLITERAL(Vector3){ x, -y, -z });
            rk_TexCoord(CLITERAL(Vector2){ u1, v1 }); rk_Vertex3D(CLITERAL(Vector3){ x, -y, z });
            rk_TexCoord(CLITERAL(Vector2){ u0, v1 }); rk_Vertex3D(CLITERAL(Vector3){ -x, -y, z });

        rk_End();
        rlSetTexture(0);

    rk_PopMatrix();
}

void rk_DrawPlanePro(Vector3 position, Vector2 size, Vector3 rotationAxis, float rotationAngle, Color color)
{
    rk_PushMatrix();
    rk_Translate(position);
    rk_Rotate(rotationAxis, rotationAngle);

    DrawPlane(Vector3Zero(), size, color);

    rk_PopMatrix();
}
void rk_DrawPlaneTexture(Vector3 position, Vector2 size, Texture2D texture, Color tint)
{
    rk_DrawPlaneTexturePro(position, size, Vector3Zero(), 0.0f, texture, CLITERAL(Rectangle){0.0f, 0.0f, (float)texture.width, -(float)texture.height}, tint);
}
void rk_DrawPlaneTextureRec(Vector3 position, Vector2 size, Texture2D texture, Rectangle src, Color tint)
{
    rk_DrawPlaneTexturePro(position, size, Vector3Zero(), 0.0f, texture, src, tint);
}
void rk_DrawPlaneTexturePro(Vector3 position, Vector2 size, Vector3 rotationAxis, float rotationAngle, Texture2D texture, Rectangle src, Color tint)
{
    if (texture.id == 0) return; // Avoid drawing if texture is not loaded
    float x = size.x * 0.5f;
    float z = size.y * 0.5f;

    float u0 = src.x / texture.width;
    float v0 = src.y / texture.height;
    float u1 = (src.x + src.width) / texture.width;
    float v1 = (src.y + src.height) / texture.height;

    rk_PushMatrix();

        rk_Translate(position);
        if (rotationAngle != 0.0f) rk_Rotate(rotationAxis, rotationAngle);

        rlSetTexture(texture.id);
        rk_Begin(RL_QUADS);

            rk_Color(tint);
            rk_Normal(CLITERAL(Vector3){ 0, 1, 0 });

            rk_TexCoord(CLITERAL(Vector2){ u0, v0 });
            rk_Vertex3D(CLITERAL(Vector3){ -x, 0.0f, -z });

            rk_TexCoord(CLITERAL(Vector2){ u0, v1 });
            rk_Vertex3D(CLITERAL(Vector3){ -x, 0.0f, z });

            rk_TexCoord(CLITERAL(Vector2){ u1, v1 });
            rk_Vertex3D(CLITERAL(Vector3){ x, 0.0f, z });

            rk_TexCoord(CLITERAL(Vector2){ u1, v0 });
            rk_Vertex3D(CLITERAL(Vector3){ x, 0.0f, -z });

        rk_End();
        rlSetTexture(0);

    rk_PopMatrix();
}

void rk_DrawGridPro(Vector3 position, int slices, float spacing, Vector3 rotationAxis, float rotationAngle, Vector3 scaling, Color color)
{
    int halfSlices = slices*0.5f;

    rk_PushMatrix();

        rk_Translate(position);
        if (rotationAngle != 0.0f) rk_Rotate(rotationAxis, rotationAngle);
        rk_Scale(scaling);

        rk_Begin(RL_LINES);

            rk_Color(color);

            for (int i = -halfSlices; i <= halfSlices; i++)
            {
                rlVertex3f((float)i*spacing, 0.0f, (float)-halfSlices*spacing);
                rlVertex3f((float)i*spacing, 0.0f, (float)halfSlices*spacing);

                rlVertex3f((float)-halfSlices*spacing, 0.0f, (float)i*spacing);
                rlVertex3f((float)halfSlices*spacing, 0.0f, (float)i*spacing);
            }

        rlEnd();

    rk_PopMatrix();
}
void rk_DrawRayWithLength(Ray ray, float length, Color color)
{
    rk_Begin(RL_LINES);

        rk_Color(color);

        rk_Vertex3D(ray.position);
        rk_Vertex3D(Vector3Add(ray.position, Vector3Scale(ray.direction, length)));
    
    rlEnd();
}

Camera rk_CreateCamera(Vector3 position, Vector3 target, float fovy)
{
    Camera camera = { 0 };
    camera.position = position;
    camera.target = target;
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = fovy;
    camera.projection = CAMERA_PERSPECTIVE;

    return camera;
}

Vector3 rk_GetCameraForward(Camera camera)
{
    return Vector3Normalize(Vector3Subtract(camera.target, camera.position));
}
Vector3 rk_GetCameraUp(Camera camera)
{
    return Vector3Normalize(camera.up);
}
Vector3 rk_GetCameraRight(Camera camera)
{
    return Vector3Normalize(Vector3CrossProduct(rk_GetCameraForward(camera), rk_GetCameraUp(camera)));
}

void rk_CameraMoveForward(Camera *camera, float distance, bool moveInWorldPlane)
{
    Vector3 forward = rk_GetCameraForward(*camera);

    if (moveInWorldPlane)
    {
        // Project vector onto world plane (the plane defined by the up vector)
        if (fabsf(camera->up.z) > 0.7071f) forward.z = 0;
        else if (fabsf(camera->up.x) > 0.7071f) forward.x = 0;
        else forward.y = 0;

        forward = Vector3Normalize(forward);
    }

    // Scale by distance
    forward = Vector3Scale(forward, distance);

    // Move position and target
    camera->position = Vector3Add(camera->position, forward);
    camera->target = Vector3Add(camera->target, forward);
}

void rk_CameraMoveUp(Camera *camera, float distance)
{
    Vector3 up = rk_GetCameraUp(*camera);

    // Scale by distance
    up = Vector3Scale(up, distance);

    // Move position and target
    camera->position = Vector3Add(camera->position, up);
    camera->target = Vector3Add(camera->target, up);
}

void rk_CameraMoveRight(Camera *camera, float distance, bool moveInWorldPlane)
{
    Vector3 right = rk_GetCameraRight(*camera);

    if (moveInWorldPlane)
    {
        // Project vector onto world plane (the plane defined by the up vector)
        if (fabsf(camera->up.z) > 0.7071f) right.z = 0;
        else if (fabsf(camera->up.x) > 0.7071f) right.x = 0;
        else right.y = 0;

        right = Vector3Normalize(right);
    }

    // Scale by distance
    right = Vector3Scale(right, distance);

    // Move position and target
    camera->position = Vector3Add(camera->position, right);
    camera->target = Vector3Add(camera->target, right);
}
void rk_CameraYaw(Camera *camera, float angle, bool rotateAroundTarget)
{
    // Up direction
    Vector3 up = rk_GetCameraUp(*camera);

    // View vector
    Vector3 targetPosition = Vector3Subtract(camera->target, camera->position);

    // Rotation axis
    Vector3 rotationAxis = up;

    // Rotate view vector around up axis
    targetPosition = Vector3RotateByAxisAngle(targetPosition, rotationAxis, angle);

    if (rotateAroundTarget)
    {
        // Move position relative to target
        camera->position = Vector3Subtract(camera->target, targetPosition);
    }
    else // Rotate around camera.position
    {
        // Move target relative to position
        camera->target = Vector3Add(camera->position, targetPosition);
    }
}

void rk_CameraPitch(Camera *camera, float angle, bool lockView, bool rotateAroundTarget, bool rotateUp)
{
    // Right direction
    Vector3 right = rk_GetCameraRight(*camera);

    // View vector
    Vector3 targetPosition = Vector3Subtract(camera->target, camera->position);

    // Rotation axis
    Vector3 rotationAxis = right;

    // Rotate view vector around right axis
    targetPosition = Vector3RotateByAxisAngle(targetPosition, rotationAxis, angle);

    if (lockView)
    {
        // Limit pitch to avoid flipping
        float dot = Vector3DotProduct(Vector3Normalize(targetPosition), rk_GetCameraUp(*camera));
        if (dot > 0.99f) targetPosition = Vector3Scale(rk_GetCameraUp(*camera), Vector3Length(targetPosition));
        else if (dot < -0.99f) targetPosition = Vector3Scale(rk_GetCameraUp(*camera), -Vector3Length(targetPosition));
    }

    if (rotateAroundTarget)
    {
        // Move position relative to target
        camera->position = Vector3Subtract(camera->target, targetPosition);
    }
    else // Rotate around camera.position
    {
        // Move target relative to position
        camera->target = Vector3Add(camera->position, targetPosition);
    }

    if (rotateUp)
    {
        // Rotate up vector around right axis
        camera->up = Vector3RotateByAxisAngle(camera->up, rotationAxis, angle);
        camera->up = Vector3Normalize(camera->up);
    }
}
void rk_CameraRoll(Camera *camera, float angle)
{
    // Forward direction
    Vector3 forward = rk_GetCameraForward(*camera);

    // Rotate up vector around forward axis
    camera->up = Vector3RotateByAxisAngle(camera->up, forward, angle);
    camera->up = Vector3Normalize(camera->up);
}

void rk_UpdateCamera(Camera* camera, float distance, float dt, int mode)
{
    rk_CameraMovementInput input = { KEY_W, KEY_S, KEY_D, KEY_A, KEY_SPACE }; // Default input keys (WASD + Space for jump)
    rk_CameraSpeedSettings speedSettings = {distance, distance, distance, distance};
    rk_UpdateCameraPro(camera, speedSettings, 0.003f, dt, mode, input); // Update camera with default settings
}

void rk_UpdateCameraWithInput(Camera* camera, float distance, float dt, int mode, rk_CameraMovementInput input)
{
    rk_CameraSpeedSettings speedSettings = {distance, distance, distance, distance};
    rk_UpdateCameraPro(camera, speedSettings, 0.003f, dt, mode, input); // Update camera with custom input
}

void rk_UpdateCameraPro(Camera* camera, rk_CameraSpeedSettings speedSettings, float dt, float mouseSensitivity, int mode, rk_CameraMovementInput input)
{
    if (camera == NULL) return; // Check for null camera pointer
    else
    {
        if (mode == CAMERA_FREE)
        {
            // Handle camera movement based on input keys
            if (IsKeyDown(input.forwardKey)) rk_CameraMoveForward(camera, speedSettings.forwardSpeed * dt, false);
            if (IsKeyDown(input.backwardKey)) rk_CameraMoveForward(camera, -speedSettings.backwardSpeed * dt, false);
            if (IsKeyDown(input.rightKey)) rk_CameraMoveRight(camera, speedSettings.rightSpeed * dt, false);
            if (IsKeyDown(input.leftKey)) rk_CameraMoveRight(camera, -speedSettings.leftSpeed * dt, false);

            // Handle camera rotation based on mouse movement
            Vector2 mouseDelta = GetMouseDelta();
            rk_CameraYaw(camera, -mouseDelta.x * mouseSensitivity, false);
            rk_CameraPitch(camera, -mouseDelta.y * mouseSensitivity, false, false, false);
        }
        
        else if (mode == CAMERA_THIRD_PERSON)
        {
            if (IsKeyDown(input.forwardKey)) rk_CameraMoveForward(camera, speedSettings.forwardSpeed * dt, true);
            if (IsKeyDown(input.backwardKey)) rk_CameraMoveForward(camera, -speedSettings.backwardSpeed * dt, true);
            if (IsKeyDown(input.rightKey)) rk_CameraMoveRight(camera, speedSettings.rightSpeed * dt, true);
            if (IsKeyDown(input.leftKey)) rk_CameraMoveRight(camera, -speedSettings.leftSpeed * dt, true);

            Vector2 mouseDelta = GetMouseDelta();

            rk_CameraYaw(camera, -mouseDelta.x * mouseSensitivity, true);
            rk_CameraPitch(camera, -mouseDelta.y * mouseSensitivity, false, true, false);
        }

        else if (mode == CAMERA_FIRST_PERSON)
        {
            // Handle camera movement based on input keys
            if (IsKeyDown(input.forwardKey)) rk_CameraMoveForward(camera, speedSettings.forwardSpeed * dt, true);
            if (IsKeyDown(input.backwardKey)) rk_CameraMoveForward(camera, -speedSettings.backwardSpeed * dt, true);
            if (IsKeyDown(input.rightKey)) rk_CameraMoveRight(camera, speedSettings.rightSpeed * dt, true);
            if (IsKeyDown(input.leftKey)) rk_CameraMoveRight(camera, -speedSettings.leftSpeed * dt, true);

            // Handle camera rotation based on mouse movement
            Vector2 mouseDelta = GetMouseDelta();
            rk_CameraYaw(camera, -mouseDelta.x * mouseSensitivity, false);
            rk_CameraPitch(camera, -mouseDelta.y * mouseSensitivity, false, false, false);
        }
    }
}


#endif // RAYLIB_TOOLKITS_IMPLEMENTATION

#if defined(__cplusplus)
}
#endif

#endif