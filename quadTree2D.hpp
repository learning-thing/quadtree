#ifndef QUADTREE_QUADTREE2D_HPP
#define QUADTREE_QUADTREE2D_HPP

#include <iostream>
#include <raylib.h>
#include <vector>

template<typename T>
struct QuadElement {
    Vector3& position;
    T* object;
    //TODO: make position a reference to a member of the actual object
    QuadElement(T* t, Vector3& pos) : object(t), position(pos) {}
};


template<typename T> class Quad {
public:
    //std::vector<T>* allElements;
    std::vector<QuadElement<T>> elements;
    size_t maxElements = 2;
    Quad(const size_t eMax = 2) : maxElements(eMax) {
        bounds = {0, 0, 0, 0};
    }
    explicit Quad(const Rectangle bounds, const size_t eMax = 2) : bounds(bounds), maxElements(eMax) {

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
    const Quad& findContainer(const Vector3& position, size_t depth=0) {
        if (depth > 20)
            return *this;
        if (isSplit) {
            for (auto& it : subQuads) {
                if ( it.covers(position) )
                    return it.findContainer(position, depth+1);
            }
        }
        return *this;
    }

    Rectangle bounds = {};
    std::vector<Quad> subQuads;
    bool isSplit = false;
};

template<typename T> class RootQuad : public Quad<T> {
public:
    std::vector<Quad<T>> subQuads;
    std::vector<QuadElement<T>>& elements;
    RootQuad(std::vector<QuadElement<T>>& elementVec) : elements(elementVec) {

    }
};

template<typename T> class QuadTree {
    size_t maxPerQuad;
public:
    Quad<T> rootQuad;
    std::vector<T> elements;
    QuadTree(const size_t maxElementsPerQuad, float with, float height) : maxPerQuad(maxElementsPerQuad), rootQuad({0, 0, with, height}) {
        elements.reserve(2048);
    }
    void insert(QuadElement<T> element) {
        rootQuad.insert(element);
    }
    void insert(T element) {
        elements.push_back(element);
        rootQuad.insert({ &elements[elements.size()-1], elements[elements.size()-1].position });
    }
    const Quad<T>& findContainer(const Vector3 position) {
        return rootQuad.findContainer(position);
    }
    void rebuild() {
        rootQuad.elements.clear();
        rootQuad.subQuads.clear();
        for (auto& it : elements) {
            rootQuad.insert({&it, it.position});
        }
    }
};

#endif //QUADTREE_QUADTREE2D_HPP
