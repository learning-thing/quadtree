//
// Created by benji on 02.07.26.
//

#ifndef QUADTREE_QUADTREE2D_HPP
#define QUADTREE_QUADTREE2D_HPP

#include <raylib.h>
#include <vector>

// Source - https://stackoverflow.com/a/7374440
// Posted by Johannes Schaub - litb
// Retrieved 2026-07-02, License - CC BY-SA 3.0



template<typename T>
struct QuadElement {
    Vector3 position;
    T* object;
    QuadElement(T* t) : object(t), position(0, 0, 0) {}
    QuadElement(T* t, const Vector3 pos) : position(pos), object(t) {}
};

template<typename T> class Quad {
public:
    std::vector<QuadElement<T>> elements;
    size_t maxElements = 2;
    Quad(const size_t eMax = 2) : maxElements(eMax) {
        bounds = {0, 0, 0, 0};
    }
    explicit Quad(const Rectangle bounds) : bounds(bounds) {

    }
    void insert(QuadElement<T> Ne) {
        if (isSplit) {
            for (int i = 0; i < 4; ++i) {
                if (subQuads[i].covers(Ne)) subQuads[i].insert(Ne);
            }
        } else {
            if (elements.size() > maxElements) {
                // Split
                split();
                for (auto& it : subQuads) {
                    it.insert(Ne);
                }
                // pass the currently owned objects too
                for (int i = 0; i < elements.size(); ++i) {
                    for (auto& it : subQuads) {
                        if (it.covers(elements[i])) {
                            it.insert(elements[i]);
                        }
                    }
                }
                elements.clear();
            } else {
                elements.push_back(Ne);
            }
        }
    }
    void split() {
        isSplit = true;
        for (int i = 0; i < 4; ++i) {
            subQuads.emplace_back(bounds);
            subQuads[i].bounds.width  /= 2;
            subQuads[i].bounds.height /= 2;
        }
        subQuads[1].bounds.x += subQuads[1].bounds.width;//top right
        subQuads[2].bounds.y += subQuads[2].bounds.height;//bottom left

        subQuads[3].bounds.x += subQuads[3].bounds.width;//bottom right
        subQuads[3].bounds.y += subQuads[3].bounds.height;//bottom right

    }
    bool covers(QuadElement<T> e) {
        if (e.position.x > bounds.x && e.position.x < bounds.x+bounds.width) {
            if (e.position.y > bounds.y && e.position.y < bounds.y+bounds.height) {
                return true;
            }
            return false;
        }
        return false;
    }
    [[nodiscard]] bool covers(const Vector3 e) const {
        if (e.x > bounds.x && e.x < bounds.x+bounds.width) {
            if (e.y > bounds.y && e.y < bounds.y+bounds.height) {
                return true;
            }
            return false;
        }
        return false;
    }
    Rectangle bounds = {};
    std::vector<Quad> subQuads;
    bool isSplit = false;
};

template<typename T> class QuadTree {
    size_t maxPerQuad;
public:
    Quad<T> rootQuad;
    QuadTree(const size_t maxElementsPerQuad, float with, float height) : maxPerQuad(maxElementsPerQuad), rootQuad({0, 0, with, height}) {

    }
    void insert(QuadElement<T> element) {
        rootQuad.insert(element);
    }
};

#endif //QUADTREE_QUADTREE2D_HPP
