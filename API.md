# raylib_toolkits 0.3.0 APIs:
```c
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
void rk_UpdateCameraWithInput(Camera* camera, float distance, float dt, int mode, CameraMovementInput input); // Update camera with custom input
void rk_UpdateCameraPro(Camera* camera, CameraSpeedSettings speedSettings, float mouseSensitivity, float dt, int mode, CameraMovementInput input); // Update camera pro

// rlgl pseudo-OpenGL wrapper functions (static inline) for convenience
static inline void rk_Begin(int mode); // Begin drawing primitives (this function is just rlBegin)
static inline void rk_End(void); // End drawing primitives (this function is just rlEnd)
static inline void rk_Vertex3D(Vector3 vertex); // Put a 3d vertex
static inline void rk_Vertex2DI(int x, int y); // Put a 2d integer typed vertex
static inline void rk_Vertex2DF(Vector2 vertex); // Put a 2d float typed (Vector2) vertex
static inline void rk_Color(Color color); // Set color
static inline void rk_NormalizedColor(Vector4 color); // Set normalized color
static inline void rk_NormalizedVector3Color(Vector3 color); // Set normalized Vector3 typed color
static inline void rk_Normal(Vector3 normal); // Set normal
static inline void rk_TexCoord(Vector2 texCoord); // Set texture coordinate
static inline void rk_PushMatrix(void); // Push matrix (this function is just rlPushMatrix)
static inline void rk_PopMatrix(void); // Pop matrix (this function is just rlPopMatrix)
static inline void rk_Translate(Vector3 translation); // Translate matrix and multiply it with the current matrix
static inline void rk_Rotate(Vector3 axis, float angle); // Rotate matrix and multiply it with the current matrix
static inline void rk_Scale(Vector3 scaling); // Scale matrix and multiply it with the current matrix
static inline void rk_MultMatrix(Matrix matrix); // Multiply the another matrix with the current matrix
static inline void rk_Viewport(Rectangle viewport); // Set the viewport area