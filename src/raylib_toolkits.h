#ifndef RAYLIB_TOOLKITS_H
#define RAYLIB_TOOLKITS_H

#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
// #include "rcamera.h

#if defined(__cplusplus)
extern "C"
{
#endif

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

// rlgl pseudo-OpenGL wrapper functions (static inline)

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
    float x = size.x * 0.5f;
    float z = size.y * 0.5f;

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
        rk_Rotate(rotationAxis, rotationAngle);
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

#endif // RAYLIB_TOOLKITS_IMPLEMENTATION

#if defined(__cplusplus)
}
#endif

#endif