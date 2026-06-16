#include <raylib.h>
#include <math.h>

#ifndef VERSION
#define VERSION "unknown"
#endif


int main(int argc, char *argv[]) {
    TraceLog(LOG_INFO, "race %s", VERSION);
    
    bool debug = false;
    if (argc > 1) {
        debug = true;
        TraceLog(LOG_INFO, "DEBUG MODE ACTIVE");
    }

    Camera3D camera = { 0 };
    camera.position = (Vector3){ 0.0, 0.0, 10.0};
    camera.target = (Vector3){ 0.0, 0.0, 0.0};
    camera.up = (Vector3){ 0.0, 1.0, 0.0 };
    camera.fovy = 30.0;  
    camera.projection = CAMERA_PERSPECTIVE; 
    float cameraPitch = 0.0;
    float cameraYaw = 0.0;
    
    void CameraUpdate(Camera3D *camera, Vector2 mouseDelta) {
        cameraPitch += mouseDelta.y/100;
        cameraYaw += mouseDelta.x/100;
        if (cameraPitch > 0.5*PI) cameraPitch = 0.5*PI;
        if (cameraPitch < -0.5*PI) cameraPitch = -0.5*PI;
        camera->position.x = 10.0 * sinf(cameraYaw) * cosf(cameraPitch);
        camera->position.y = 10.0 * sinf(cameraPitch);
        camera->position.z = 10.0 * cosf(cameraYaw) * cosf(cameraPitch);
    }
    
    InitWindow(1000,1000,"race");
    SetTargetFPS(120);
    DisableCursor();
    while (!WindowShouldClose()){
        CameraUpdate(&camera,GetMouseDelta());

        BeginDrawing();
        ClearBackground(BLACK);
            BeginMode3D(camera);
                DrawCubeWires((Vector3){0, 0, 0},0.5, 0.5, 0.5, RED);
                // DrawSphereWires((Vector3){0.0, 0.0, 0.0},1.0, 10, 10, RED);
            EndMode3D();
        EndDrawing();
    }

    
    CloseWindow();
    return 0;

}