#ifndef QUADTREE_QUADTREE3D_HPP
#define QUADTREE_QUADTREE3D_HPP
#include <iostream>
#include <raylib.h>
#include <vector>
#include <raymath.h>

//TODO: Make 3D

template<typename T>
struct QuadElement {
    T object;
    Vector3 position;
};

inline BoundingBox quarterBox(BoundingBox b) {
    const float width  = b.min.x - b.max.x;
    const float height = b.min.y - b.max.y;
    const float depth  = b.min.z - b.max.z;
    b.max.x = b.min.x + width  / 2;
    b.max.y = b.min.y + height / 2;
    b.max.z = b.min.z + depth  / 2;
    return b;
}

inline BoundingBox moveBox(BoundingBox b, Vector3 v) {
    b.min+=v;
    b.max+=v;
    return b;
}

template<typename T>
struct Quad {
    bool m_bIsSplit = false;
    std::vector<QuadElement<T>>& m_dvAllElements;
    std::vector<size_t> m_dvElements;
    size_t m_iMaxElements;
    BoundingBox m_rBounds;
    std::vector<Quad> m_dvSubQuads;
    Quad(std::vector<QuadElement<T>>& allElements, const size_t maxElements, const BoundingBox bounds)
        : m_dvAllElements(allElements), m_iMaxElements(maxElements), m_rBounds(bounds) {
        m_dvSubQuads.reserve(8);
        m_dvElements.reserve(maxElements);
    }
    [[nodiscard]] bool covers(const Vector3 e) const {
        if (        e.x > m_rBounds.min.x && e.x < m_rBounds.max.x) { // within x
            if (    e.y > m_rBounds.min.y && e.y < m_rBounds.max.y) { // within y
                if (e.z > m_rBounds.min.z && e.z < m_rBounds.max.z) { // within z
                    return true;
                }
            }
            return false;
        }
        return false;
    }
    void insert(const size_t id) {
        const auto& element = m_dvAllElements[id];
        if (m_bIsSplit) {
            for (auto& subQuad : m_dvSubQuads) {
                if (subQuad.covers(element.position)) {
                    subQuad.insert(id);
                    break;
                }
            }
        } else {
            if (m_dvElements.size() > m_iMaxElements-1) {
                splitIfNeededRecursive(id);
            } else {
                m_dvElements.push_back(id);
            }
        }
    }
    void split(size_t causeElementID) {
        const auto& newElement = m_dvAllElements[causeElementID];
        m_bIsSplit = true;
        for (int i = 0; i < 8; ++i) {
            m_dvSubQuads.emplace_back(m_dvAllElements, m_iMaxElements, quarterBox(m_rBounds));
        }


        // Insert the new element (the reason for the split)
        for (auto& it : m_dvSubQuads) {
            if (it.covers(newElement.position))
                it.insert(causeElementID);
        }

        // Insert the ex-children
        for (size_t element = 0; element < m_dvElements.size(); ++element) {
            //for (auto& subQuad : m_vdSubQuads) {
            for (int si = 0; si < m_dvSubQuads.size(); ++si) {
                if (m_dvSubQuads[si].covers( m_dvAllElements[m_dvElements[element]].position) ) {

                    m_dvSubQuads[si].insert( m_dvElements[element] );
                    break;
                }
            }
        }
    }
    void splitIfNeededRecursive(const size_t elementID) {
        if (m_dvElements.size()+1 > m_iMaxElements) {
            split(elementID);
            m_dvElements.clear();//Do we really need to clear?
            return;
        }
        if (m_bIsSplit) for (int i = 0; i < m_iMaxElements; ++i) {
            m_dvSubQuads[i].splitIfNeededRecursive(elementID);
        }
    }
    Quad& findContainer(const Vector3& position, size_t depth=0) {
        if (depth > 20) return *this;
        if (m_bIsSplit) {
            for (auto& subQuad : m_dvSubQuads) {
                if (subQuad.covers(position)) return subQuad.findContainer(position, depth+1);
            }
        }
        return *this;
    }
    std::vector<QuadElement<T>*> getElements() const {
        std::vector<QuadElement<T>*> elements;
        for (size_t i = 0; i < m_dvElements.size(); ++i) {
            elements.push_back( &m_dvAllElements[m_dvElements[i]] );
        }
        return elements;
    }
    size_t getElementCount() const {
        return m_dvElements.size();
    }
    // Reset me
    void clear() {
        m_bIsSplit = false;
        m_dvElements.clear();
        m_dvSubQuads.clear();
    }
};

template <typename T>
class QuadTree {
    size_t m_iMaxElementsPerQuad;
    std::vector<QuadElement<T>> m_dvElements;
public:
    Quad<T> rootQuad;
    QuadTree(const size_t maxElements, float width, float height)
        : m_iMaxElementsPerQuad(maxElements), rootQuad(m_dvElements, maxElements, {0, 0, width, height}) {

    }
    void insert(T element, Vector3 position) {
        size_t s = m_dvElements.size();
        m_dvElements.push_back({element, position});
        rootQuad.insert(s);
        //std::cout << s << std::endl;
    }
    void rebuild() {
        rootQuad.clear();
        for (size_t i = 0; i < m_dvElements.size(); ++i) {
            rootQuad.insert(i);
            //std::clog << "reinserted " << i << std::endl;
        }
    }
    Quad<T>& findContainer(const Vector3 byPos) {
        return rootQuad.findContainer(byPos);
    }
    size_t getElementCount() const {
        return m_dvElements.size();
    }
    QuadElement<T>& operator[](const size_t i) {
        return m_dvElements[i];
    }
};


#endif //QUADTREE_QUADTREE3D_HPP
