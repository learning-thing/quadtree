#include <cmath>
#include <raylib.h>
#include "quadTree2D.hpp"
#include <string>

class Entity {
public:
    Color color = WHITE;
    Vector3 position;
};

bool drawDebug = true;

template <typename T>
void DrawQuad(const Quad<T>& q) {
    if (drawDebug) {
        DrawRectangleLinesEx(q.bounds, 1, q.covers({static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()), 0}) ? RED : GREEN);
        if (!q.isSplit)
            DrawText(std::to_string(q.elements.size()).c_str(), q.bounds.x+5, q.bounds.y+5, 10, WHITE);
    }
    if (q.isSplit) {
        for (const auto& it : q.subQuads) {
            DrawQuad(it);
        }
    } else {
        for (const auto& it : q.elements)
            DrawCircle(it.position.x, it.position.y, 10,
                q.covers({static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()), 0}) ? RED : WHITE
            );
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
    SetTargetFPS(100);
    SetWindowMonitor(GetMonitorCount()-2);

    //std::vector<Entity> entities;
    QuadTree<Entity> quad_tree(10, GetScreenWidth()-1, GetScreenHeight()-1);
    //entities.reserve(2048);

    while (!WindowShouldClose()) {
        quad_tree.rebuild();
        BeginDrawing();
            DrawFPS(10, 10);
            //UpdateCamera(&camera, CAMERA_ORBITAL);
            ClearBackground(BLACK);
            DrawQuad(quad_tree.rootQuad);
            if (IsKeyPressed(KEY_SPACE)) {
                drawDebug = !drawDebug;
            }
        //DrawText(std::to_string(entities.size()).c_str(), 10, 60, 14, WHITE);
        EndDrawing();
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            quad_tree.insert((Entity){WHITE, (Vector3){static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()), 0}});
        }

        const auto& elements = quad_tree.findContainer((Vector3){static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()), 0.0f});
        for (const auto& element : elements.elements) {
            DrawLine(element.position.x, element.position.y, GetMouseX(), GetMouseY(), WHITE);
        }
        //quad_tree.rebuild(entities);
        //auto aQ = quad_tree.findContainer((Vector3){static_cast<float>(GetMouseX()), static_cast<float>(GetMouseY()), 0.0f});
    }
    return 0;
}