//
// Created by benji on 02.07.26.
//

#ifndef QUADTREE_QUADTREE2D_HPP
#define QUADTREE_QUADTREE2D_HPP

#include <iostream>
#include <raylib.h>
#include <vector>

template<typename T>
struct QuadElement {
    Vector3 position;
    T* object;
    QuadElement(T* t) : object(t), position() {}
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
                if (subQuads[i].covers(Ne)) {
                    subQuads[i].insert(Ne);
                    break;
                }
            }
        } else {
            if (elements.size()+1 > maxElements) {
                // Split
                //split();
                splitIfNeededRecursive(Ne);
            } else {
                elements.push_back(Ne);
            }
        }
    }
    void split(QuadElement<T>& Ne) {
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

        for (auto& it : subQuads) {
            if (it.covers(Ne.position)) it.insert(Ne);
        }
        // pass the currently owned objects too
        for (size_t i = 0; i < elements.size(); ++i) {
            //for (auto& subQuad : subQuads) {
            for (int si = 0; si < subQuads.size(); ++si) {
                if (subQuads[si].covers(elements[i].position)) {
                    //std::cout <<
                    subQuads[si].insert(elements[i]);
                    break;
                }
            }
        }
    }
    void splitIfNeededRecursive(QuadElement<T>& Ne) {
        if (elements.size()+1 > maxElements) {
            split(Ne);
            elements.clear();
            return;
        }
        if (isSplit) for (int i = 0; i < maxElements; ++i) {
            subQuads[i].splitIfNeededRecursive(Ne);
        }
    }
    bool covers(const QuadElement<T>& e) {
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
    const Quad& findContainer(const Vector3& position) {
        if (isSplit) {
            for (auto& it : subQuads) {
                if (it.covers(position))
                    return findContainer(position);
            }
        }
        return *this;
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
    const Quad<T>& findContainer(const Vector3 position) {
        return rootQuad.findContainer(position);
    }
};

#endif //QUADTREE_QUADTREE2D_HPP
