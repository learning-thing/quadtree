#include <chrono>
#include <cmath>
#include <raylib.h>
#include "quadTree2D.hpp"
#include <string>
#include <raymath.h>

constexpr unsigned short circleRadius = 10;

class Entity {
public:
    Color color = WHITE;
    Vector3 velocity = {0, 0, 0};
};

bool drawDebug = true;

template <typename T>
void DrawQuad(const Quad<T>& q) {
    if (q.m_bIsSplit)
        DrawRectangle(q.m_rBounds.x, q.m_rBounds.y, q.m_rBounds.width, q.m_rBounds.height, ColorAlpha(WHITE, 0.01));
    if (drawDebug) {
        //DrawRectangleLinesEx(q.m_rBounds, 1, q.covers({static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()), 0}) ? RED : GREEN);

        /*
        if (!q.m_bIsSplit)
            DrawText(std::to_string(q.m_dvElements.size()).c_str(), q.m_rBounds.x+5, q.m_rBounds.y+5, 10, WHITE);
        */
    }
    if (q.m_bIsSplit) {
        for (const auto& it : q.m_dvSubQuads) {
            DrawQuad(it);
        }
    } else if (!drawDebug) {
        for (const auto& it : q.getElements()) {
            DrawCircle(it->position.x, it->position.y, 10,
                q.covers({static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()), 0}) ? RED : WHITE
            );
        }

    }
}

float dist(const Vector3& a, const Vector3& b) {
    const float aa = a.x-b.x;
    const float ab = a.y-b.y;
    return sqrt(aa*aa+ab*ab);
}

Camera3D camera = {
    {100, 100, 100},
    {0, 0, 0},
    {0, 1, 0},
    70,
    CAMERA_PERSPECTIVE
};

int main(int argc, char **argv) {
    InitWindow(1920, 1080, "Hello Quadtree");
    ToggleBorderlessWindowed();
    SetTargetFPS(200);
    SetWindowMonitor(GetMonitorCount()-2);

    //std::vector<Entity> entities;
    QuadTree<Entity> quad_tree(3, GetScreenWidth()-1, GetScreenHeight()-1);
    //entities.reserve(2048);

    while (!WindowShouldClose()) {
        quad_tree.rebuild();
        BeginDrawing();

            //UpdateCamera(&camera, CAMERA_ORBITAL);
            ClearBackground(BLACK);
            DrawQuad(quad_tree.rootQuad);
            if (IsKeyPressed(KEY_SPACE)) {
                drawDebug = !drawDebug;
            }
        //DrawText(std::to_string(entities.size()).c_str(), 10, 60, 14, WHITE);
        DrawFPS(10, 10);
        EndDrawing();
        //if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) & !(static_cast<int>(GetTime()*100) % 1)) {
            quad_tree.insert(
                {
                    (Entity){WHITE}},
                    (Vector3){
                        static_cast<float>(GetMouseX()+GetRandomValue(-10, 10)),
                        static_cast<float>(GetMouseY()+GetRandomValue(-10, 10)),
                        0
                    }
                );
            std::cout << quad_tree.getElementCount() << " balls" << std::endl;
        }

        const auto& elements = quad_tree.findContainer((Vector3){static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()), 0.0f});
        /*
        for (const auto& element : elements.elements) {
            DrawLine(element.position.x, element.position.y, GetMouseX(), GetMouseY(), WHITE);
        }*/
        const auto start = std::chrono::steady_clock::now();
        quad_tree.rebuild();
        const auto finish = std::chrono::steady_clock::now();

        /*
        std::cout << "Took: " << static_cast<int>(std::chrono::duration_cast<std::chrono::microseconds>(finish-start).count()) <<
            " microseconds to rebuild entire quadtree with " << quad_tree.getElementCount() << " elements."
            << std::endl;
        */
        // auto aQ = quad_tree.findContainer((Vector3){static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()), 0.0f});

        //Physics

        for (size_t i = 0; i < quad_tree.getElementCount(); ++i) {
            //gravity
            //quad_tree[i].object.velocity.y += GetFrameTime() * 2;
            quad_tree[i].position += quad_tree[i].object.velocity * GetFrameTime()*50;

            if (quad_tree[i].position.y > GetScreenHeight()-circleRadius) {
                quad_tree[i].position.y = GetScreenHeight()-circleRadius;
                quad_tree[i].object.velocity.y *= -.5;
            }
            if (quad_tree[i].position.y < 0) {
                quad_tree[i].position.y = 0;
                quad_tree[i].object.velocity.y *= -.5;
            }
            if (quad_tree[i].position.x > GetScreenWidth()) {
                quad_tree[i].position.x = GetScreenWidth();
                quad_tree[i].object.velocity.x *= -.5;
            }
            if (quad_tree[i].position.x < 0) {
                quad_tree[i].position.x = 0;
                quad_tree[i].object.velocity.x *= -.5;
            }

            auto nearElements = quad_tree.findContainer( quad_tree[i].position).getElements();
            for (auto& partnerA : nearElements ) {
                for (auto& partnerB : nearElements ) {
                    auto dir = partnerA->position-partnerB->position;
                    if (Vector3Length(dir) < circleRadius*2) {
                        partnerA->object.velocity = (partnerA->object.velocity+partnerB->object.velocity)/2;
                        const Vector3 idealPos = partnerB->position+Vector3Normalize(dir)*circleRadius*2;
                        const Vector3 previousPos = partnerA->position;
                        partnerA->position += (idealPos-partnerA->position)/2;
                        partnerA->object.velocity += (partnerA->position-previousPos)*.1;
                        partnerB->object.velocity -= (partnerA->position-previousPos)*.1;
                    }
                }
            }
        }




    }
    return 0;
}