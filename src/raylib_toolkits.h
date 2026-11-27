#ifndef RAYLIB_TOOLKITS_H
#define RAYLIB_TOOLKITS_H

#include "external/raylib.h"
#include "external/raymath.h"
#include "external/rlgl.h"
// #include "external/rcamera.h

#if defined(__cplusplus)
extern "C"
{
#endif

// Basic cube drawing functions
void rk_DrawCubePro(Vector3 position, float width, float height, float length, Vector3 rotationAxis, float rotationAngle, Color color);         // Draw cube with rotation
void rk_DrawCubeProV(Vector3 position, Vector3 size, Vector3 rotationAxis, float rotationAngle, Color color);                                   // Draw cube with rotation (Vector version)
void rk_DrawCubeWiresPro(Vector3 position, float width, float height, float length, Vector3 rotationAxis, float rotationAngle, Color color);    // Draw wires cube with rotation
void rk_DrawCubeWiresProV(Vector3 position, Vector3 size, Vector3 rotationAxis, float rotationAngle, Color color);                              // Draw wires cube with rotation (Vector version)

// Basic texture cube drawing functions
void rk_DrawCubeTexture(Vector3 position, float width, float height, float length, Texture2D texture, Color tint);      // Draw cube with texture
void rk_DrawCubeTextureV(Vector3 position, Vector3 size, Texture2D texture, Color tint);                                // Draw cube with texture (Vector version)
void rk_DrawCubeTextureRec(Vector3 position, float width, float height, float length, Texture2D texture, Rectangle src, Color tint); // Draw cube with texture and can set the src
void rk_DrawCubeTextureRecV(Vector3 position, Vector3 size, Rectangle src, Texture2D texture, Color tint); // Draw cube with texture and can set the src (Vector version)
void rk_DrawCubeTexturePro(Vector3 position, float width, float height, float length, Vector3 rotationAxis, float rotationAngle, Texture2D texture, Rectangle src, Color tint); // Draw rotation cube with texture and can set the src
void rk_DrawCubeTextureProV(Vector3 position, Vector3 size, Vector3 rotationAxis, float rotationAngle, Texture2D texture, Rectangle src, Color tint); // Draw rotation cube with texture and can set the src (Vector version)

// rlgl pesudo-OpenGL 1.1 wrapper functions
void rk_Begin(int mode);                    // Begin drawing primitives (this function is just rlBegin)
void rk_End(void);                          // End drawing primitives (this function is just rlEnd)
void rk_Vertex3D(Vector3 vertex);           // Put a 3d vertex
void rk_Vertex2DI(int x, int y);            // Put a 2d integer typed vertex
void rk_Vertex2DF(Vector2 vertex);          // Put a 2d float typed vertex
void rk_Color(Color color);                 // Set color
void rk_NormalizedColor(Vector4 color);     // Set normalized color
void rk_NormalizedVector3Color(Vector3 color); // Set normalized vector 3 typed color 
void rk_Normal(Vector3 normal);             // Set normal
void rk_TexCoord(Vector2 texCoord);         // Set texture coordinate
void rk_PushMatrix(void);                   // Push matrix (this function is just rlPushMatrix)
void rk_PopMatrix(void);                    // Pop matrix (this function is just rlPopMatrix)
void rk_Translate(Vector3 translation);     // Translate matrix and multiply it with the current matrix
void rk_Rotate(Vector3 rotation, float angle); // Rotate matrix and multiply it with the current matrix
void rk_Scale(Vector3 scaling);             // Scale matrix and multiply it with the current matrix
void rk_MultMatrix(Matrix matrix);          // Multiply the another matrix with the current matrix
void rk_Viewport(Rectangle viewport);       // Set the viewport area

#ifdef RAYLIB_TOOLKITS_IMPLEMENTATION

void rk_DrawCubePro(Vector3 position, float width, float height, float length, Vector3 rotationAxis, float rotationAngle, Color color)
{
    rlPushMatrix();
    rlTranslatef(position.x, position.y, position.z);
    rlRotatef(rotationAngle, rotationAxis.x, rotationAxis.y, rotationAxis.z);
    
    DrawCube(Vector3Zero(), width, height, length, color);

    rlPopMatrix();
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
    rk_DrawCubeTextureProV(position, CLITERAL(Vector3){width, height, length}, Vector3Zero(), 0.0f, texture, CLITERAL(Rectangle){0}, tint);
}
void rk_DrawCubeTextureV(Vector3 position, Vector3 size, Texture2D texture, Color tint)
{
    rk_DrawCubeTextureProV(position, size, Vector3Zero(), 0.0f, texture, CLITERAL(Rectangle){0}, tint);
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

void rk_Begin(int mode)
{
    rlBegin(mode);
}
void rk_End(void)
{
    rlEnd();
}
void rk_Vertex3D(Vector3 vertex)
{
    rlVertex3f(vertex.x, vertex.y, vertex.z);
}
void rk_Vertex2DI(int x, int y)
{
    rlVertex2i(x, y);
}
void rk_Vertex2DF(Vector2 vertex)
{
    rlVertex2f(vertex.x, vertex.y);
}
void rk_Color(Color color)
{
    rlColor4ub(color.r, color.g, color.b, color.a);
}
void rk_NormalizedColor(Vector4 color)
{
    rlColor4f(color.x, color.y, color.z, color.w);
}
void rk_NormalizedVector3Color(Vector3 color)
{
    rlColor3f(color.x, color.y, color.z);
}
void rk_Normal(Vector3 normal)
{
    rlNormal3f(normal.x, normal.y, normal.z);
}
void rk_TexCoord(Vector2 texCoord)
{
    rlTexCoord2f(texCoord.x, texCoord.y);
}
void rk_PushMatrix(void)
{
    rlPushMatrix();
}
void rk_PopMatrix(void)
{
    rlPopMatrix();
}
 void rk_Translate(Vector3 translation)
{
    rlTranslatef(translation.x, translation.y, translation.z);
}
void rk_Rotate(Vector3 rotation, float angle)
{
    rlRotatef(angle, rotation.x, rotation.y, rotation.z);
}
void rk_Scale(Vector3 scaling)
{
    rlScalef(scaling.x, scaling.y, scaling.z);
}
void rk_MultMatrix(Matrix matrix)
{
    rlMultMatrixf(MatrixToFloat(matrix));
}
void rk_Viewport(Rectangle viewport)
{
    rlViewport((int)viewport.x, (int)viewport.y, (int)viewport.width, (int)viewport.height);
}

#endif // RAYLIB_TOOLKITS_IMPLEMENTATION

#if defined(__cplusplus)
}
#endif

#endif