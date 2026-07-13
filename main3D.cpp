#include <assert.h>
#include <chrono>
#include <cmath>
#define CAMERA_MOVE_SPEED 500
#include <raylib.h>


#include "quadtree3D.hpp"
#include <string>
#include <raymath.h>

#include "rcamera.h"

constexpr float circleRadius = .45;

class Entity {
public:
    Color color = WHITE;
    Vector3 velocity = {0, 0, 0};
};

bool drawDebug = true;
bool gravity = false;

template <typename T>
void DrawQuad(const Quad<T>& q) {

    if (drawDebug) {
        //DrawRectangleLinesEx(q.m_rBounds, 1, q.covers({static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()), 0}) ? RED : GREEN);
        if (!q.m_bIsSplit) {
            DrawBoundingBox(q.m_rBounds, BLUE);
        }
        /*
        if (!q.m_bIsSplit)
            DrawText(std::to_string(q.m_dvElements.size()).c_str(), q.m_rBounds.x+5, q.m_rBounds.y+5, 10, WHITE);
        */
    }
    if (q.m_bIsSplit) {
        for (const auto& it : q.m_dvSubQuads) {
            DrawQuad(it);
        }
    } else {
        for (const auto& it : q.getElements()) {
            /*
            DrawCircle(it->position.x, it->position.y, circleRadius,
                q.covers({static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()), 0}) ? RED : WHITE
            );*/
            //const float backPerc = it->position.x/10;
            /*
            DrawSphereEx(it->position, circleRadius*.1, 3, 3, ColorAlpha(RED , .5+backPerc)  );
            DrawSphereEx(it->position, circleRadius*.1, 3, 3, ColorAlpha(BLUE, .5-backPerc) );
            */
            DrawSphereEx(it->position, circleRadius, 3, 3, BLUE );
            DrawSphereEx(it->position+(Vector3){circleRadius/10, 0, 0}, circleRadius, 3, 3, ColorAlpha(BLACK, .2) );
        }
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
    SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));
    SetWindowMonitor(GetMonitorCount()-2);

    const float quadtreeRadius = 10;

    //std::vector<Entity> entities;
    QuadTree<Entity> quad_tree(10, {-quadtreeRadius, -quadtreeRadius, -quadtreeRadius, quadtreeRadius, quadtreeRadius, quadtreeRadius});
    //entities.reserve(2048);

    Camera3D camera = {
        .position = {0, quadtreeRadius/2, -quadtreeRadius*2},
        .target = {0, quadtreeRadius/2, 0},
        .up = {0, 1, 0},
        .fovy = 75,
        .projection = CAMERA_PERSPECTIVE
    };

    DisableCursor();
    while (!WindowShouldClose()) {
        //UpdateCamera(&camera, CAMERA_ORBITAL);
        UpdateCamera(&camera, CAMERA_FREE);
        quad_tree.rebuild();
        BeginDrawing();
            if (IsKeyPressed(KEY_G)) gravity = !gravity;
            //UpdateCamera(&camera, CAMERA_ORBITAL);
            BeginMode3D(camera);
            ClearBackground(BLACK);
            DrawQuad(quad_tree.rootQuad);
            if (IsKeyPressed(KEY_SPACE)) {
                drawDebug = !drawDebug;
            }
            for (const auto& it : quad_tree.m_dvElements) {
                //DrawBoundingBox(it., GREEN);
                //DrawSphereEx(it.position, circleRadius*0.1, 5, 5, WHITE);
            }

        //Physics
        for (size_t i = 0; i < quad_tree.getElementCount(); ++i) {
            auto& it = quad_tree[i];
            it.position += it.object.velocity * GetFrameTime();

            //gravity
            it.object.velocity.y -= GetFrameTime() * 10;

            float bounciness = .5;
            auto& partnerA = quad_tree[i];
            const auto nearElements = quad_tree.findContainer( quad_tree[i].position).getElements();

            for (auto& partnerB : nearElements ) {
                const auto dir = partnerA.position-partnerB->position;
                float dirLen = Vector3Length(dir);
                //assert(nearElements.size() < 4);
                if (dirLen < circleRadius*2) {
                    const auto idealPos = partnerB->position+Vector3Normalize(dir)*circleRadius*2;
                    const auto avgVel = (partnerA.object.velocity+partnerB->object.velocity)/2;
                    partnerA.object.velocity = avgVel;
                    //partnerB->object.velocity = avgVel;

                    partnerA.object.velocity += Vector3Normalize(dir)*.5;
                    partnerB->object.velocity -= Vector3Normalize(dir)*.5;
                    //partnerA.object.velocity += Vector3Normalize(idealPos-partnerA.position)*.1;
                }
            }
            if (it.position.y < circleRadius) {
                it.position.y = circleRadius;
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
            if (it.position.z > quadtreeRadius) {
                it.position.z = quadtreeRadius;
                it.object.velocity.z *= -bounciness;
            }
        }

        EndMode3D();
        DrawFPS(10, 10);

        EndDrawing();
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) & !(static_cast<int>(GetTime()*10) % 1)) {
            quad_tree.insert(
                {
                    (Entity){WHITE, camera.target-camera.position}}, camera.position - (Vector3){0.0f, circleRadius*1.5, 0.0f}
                    /*
                    (Vector3){
                        static_cast<float>(GetRandomValue(-1000, 1000)*0.001*quadtreeRadius),
                        static_cast<float>(GetRandomValue(-1000, 1000)*0.001*quadtreeRadius),
                        static_cast<float>(GetRandomValue(-1000, 1000)*0.001*quadtreeRadius)
                    }*/
                );
            std::cout << quad_tree.getElementCount() << " balls" << std::endl;
        }
        //std::cout << quad_tree.findContainer({0, 0, 0}).getElements().size() << std::endl;
    }
    return 0;
}