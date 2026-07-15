#include <assert.h>
#include <chrono>
#include <cmath>
#define CAMERA_MOVE_SPEED 500
#include <raylib.h>
#define RLIGHTS_IMPLEMENTATION
#include "rlights.h"
#include "quadtree3D.hpp"
#include <string>
#include <raymath.h>

#include "rcamera.h"

constexpr float circleRadius = 1;

class Entity {
public:
    Color color = WHITE;
    Vector3 velocity = {0, 0, 0};
};

bool drawDebug = true;
bool gravity = false;

Mesh ballMesh;// = GenMeshSphere(5, 5, 5);
Material defaultMat;// = LoadMaterialDefault();
size_t activeCount = 0;//active instances
const float quadtreeRadius = 100;
constexpr size_t maxInstances = 100000;
Matrix transforms[maxInstances];

template <typename T>
void DrawQuad(const Quad<T>& q) {
    if (drawDebug) {
        //DrawRectangleLinesEx(q.m_rBounds, 1, q.covers({static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()), 0}) ? RED : GREEN);
        if (!q.m_bIsSplit) {
            DrawBoundingBox(q.m_rBounds, BLUE);
        }
    }
    if (q.m_bIsSplit) {
        for (const auto& it : q.m_dvSubQuads) {
            DrawQuad(it);
        }
    } else {

    }
}

float dist(const Vector3& a, const Vector3& b) {
    const float aa = a.x-b.x;
    const float ab = a.y-b.y;
    return sqrt(aa*aa+ab*ab);
}


int main(int argc, char **argv) {
    InitWindow(1920, 1080, "Hello Quadtree");
    ToggleBorderlessWindowed();
    defaultMat = LoadMaterialDefault();
    ballMesh = GenMeshSphere(circleRadius, 15, 15);
    //SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));
    SetWindowMonitor(GetMonitorCount()-2);

    for (auto & transform : transforms) {
        Matrix translation = MatrixTranslate((float)GetRandomValue(-50, 50), (float)GetRandomValue(-50, 50), (float)GetRandomValue(-50, 50));
        Vector3 axis = Vector3Normalize((Vector3){ (float)GetRandomValue(0, 360), (float)GetRandomValue(0, 360), (float)GetRandomValue(0, 360) });
        float angle = (float)GetRandomValue(0, 180)*DEG2RAD;
        Matrix rotation = MatrixRotate(axis, angle);

        transform = MatrixMultiply(rotation, translation);
        transform = MatrixMultiply(transform, MatrixScale(circleRadius, circleRadius, circleRadius));
    }

    QuadTree<Entity> quad_tree(5, {-quadtreeRadius, -quadtreeRadius, -quadtreeRadius, quadtreeRadius, quadtreeRadius, quadtreeRadius});

    Camera3D camera = {
        .position = {0, circleRadius*5, circleRadius*5},
        .target = {0, circleRadius, 0},
        .up = {0, 1, 0},
        .fovy = 75,
        .projection = CAMERA_PERSPECTIVE
    };

    DisableCursor();
    Shader instanceShader = LoadShader("lighting_instanced.vs", "lighting.fs");
    defaultMat.shader = instanceShader;
    CreateLight(LIGHT_DIRECTIONAL,{10, 10, 10}, {0, 0, 0}, WHITE, instanceShader);
    Vector4 ambientCol = {.10, .10, .15, 1};
    SetShaderValue(instanceShader, GetShaderLocation(instanceShader, "ambient"), &ambientCol, SHADER_UNIFORM_VEC4);
    int viewPosLoc = GetShaderLocation(instanceShader, "viewPos");
    while (!WindowShouldClose()) {
        SetShaderValue(instanceShader, viewPosLoc, &camera.position, SHADER_UNIFORM_VEC3);
        UpdateCamera(&camera, CAMERA_FREE);
        quad_tree.rebuild();
        BeginDrawing();
            if (IsKeyPressed(KEY_G)) gravity = !gravity;
            BeginMode3D(camera);
            ClearBackground(BLACK);
            DrawGrid(10, quadtreeRadius/10);
            DrawQuad(quad_tree.rootQuad);
            if (IsKeyPressed(KEY_SPACE)) {
                drawDebug = !drawDebug;
            }

            // Draw instanced
            DrawMeshInstanced(ballMesh, defaultMat, transforms, activeCount < maxInstances-1 ? activeCount : maxInstances-1);

            //Physics
            for (size_t i = 0; i < quad_tree.getElementCount(); ++i) {
                auto& it = quad_tree[i];
                it.position += it.object.velocity * GetFrameTime();

                //gravity
                it.object.velocity.y -= GetFrameTime() * 10;

                float bounciness = .5;
                auto&[object, position] = quad_tree[i];
                const auto nearElements = quad_tree.findContainer( quad_tree[i].position).getElements();

                for (auto& partnerB : nearElements ) {
                    const auto dir = position-partnerB->position;
                    float dirLen = Vector3Length(dir);
                    if (dirLen < circleRadius*2) {
                        const auto avgVel = (object.velocity+partnerB->object.velocity)/2;
                        object.velocity = avgVel;

                        object.velocity += Vector3Normalize(dir)*.5;
                        partnerB->object.velocity -= Vector3Normalize(dir)*.5;
                    }
                }
                if (it.position.y < -quadtreeRadius + circleRadius) {
                    it.position.y = -quadtreeRadius + circleRadius;
                    it.object.velocity.y *= -bounciness;
                }
                if (it.position.y > quadtreeRadius - circleRadius) {
                    it.position.y = quadtreeRadius - circleRadius;
                    it.object.velocity.y *= -bounciness;
                }
                if (it.position.x < -quadtreeRadius + circleRadius) {
                    it.position.x = -quadtreeRadius + circleRadius;
                    it.object.velocity.x *= -bounciness;
                }
                if (it.position.x > quadtreeRadius - circleRadius) {
                    it.position.x = quadtreeRadius - circleRadius;
                    it.object.velocity.x *= -bounciness;
                }
                if (it.position.z < -quadtreeRadius + circleRadius) {
                    it.position.z = -quadtreeRadius + circleRadius;
                    it.object.velocity.z *= -bounciness;
                }
                if (it.position.z > quadtreeRadius - circleRadius) {
                    it.position.z = quadtreeRadius - circleRadius;
                    it.object.velocity.z *= -bounciness;
                }

                Matrix translation = MatrixTranslate(it.position.x, it.position.y, it.position.z);
                Matrix rotation = MatrixIdentity();
                transforms[i] = MatrixMultiply(rotation, translation);
            }

            EndMode3D();
            DrawFPS(10, 10);
        EndDrawing();
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) ) {
            activeCount++;
            Matrix translation = MatrixTranslate(camera.position.x, camera.position.y, camera.position.z);
            transforms[activeCount] = translation;
            if (quad_tree.getElementCount() < maxInstances-1)
                quad_tree.insert(
                    { (Entity){WHITE, (camera.target-camera.position)*10 } },
                    camera.position + (Vector3){circleRadius, -circleRadius*2, circleRadius }
                );
            std::cout << quad_tree.getElementCount() << " balls" << std::endl;
        }
    }
    return 0;
}