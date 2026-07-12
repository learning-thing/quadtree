#ifndef QUADTREE_QUADTREE2D_HPP
#define QUADTREE_QUADTREE2D_HPP

#include <iostream>
#include <raylib.h>
#include <vector>

template<typename T>
struct QuadElement {
    Vector3 position;
    size_t objectID;
};

template<typename T>
struct Quad {
    bool m_bIsSplit = false;
    std::vector<QuadElement<T>>& m_dvAllElements;
    std::vector<size_t> m_dvElements;
    size_t m_iMaxElements;
    Rectangle m_rBounds;
    std::vector<Quad> m_dvSubQuads;
    Quad(std::vector<QuadElement<T>>& allElements, const size_t maxElements, const Rectangle bounds)
        : m_dvAllElements(allElements), m_iMaxElements(maxElements), m_rBounds(bounds) {

    }
    [[nodiscard]] bool covers(const Vector3 e) const {
        if (e.x > m_rBounds.x && e.x < m_rBounds.x+m_rBounds.width) {
            if (e.y > m_rBounds.y && e.y < m_rBounds.y+m_rBounds.height) {
                return true;
            }
            return false;
        }
        return false;
    }
    void insert(const size_t id) {
        const auto& element = m_dvAllElements[id];
        if (m_bIsSplit) {
            for (const auto& subQuad : m_dvSubQuads) {
                if (subQuad.covers(element.position)) {
                    subQuad.insert(id);
                    break;
                }
            }
        } else {
            if (m_dvAllElements.size()+1 > m_iMaxElements) {
                splitIfNeededRecursive(id);
            } else {
                m_dvElements.push_back(id);
            }
        }
    }
    void split(size_t causeElementID) {
        const auto& Ne = m_dvAllElements[causeElementID];
        m_bIsSplit = true;
        for (int i = 0; i < 4; ++i) {
            m_dvSubQuads.emplace_back(m_rBounds);
            m_dvSubQuads[i].bounds.width  /= 2;
            m_dvSubQuads[i].bounds.height /= 2;
        }
        m_dvSubQuads[1].bounds.x += m_dvSubQuads[1].bounds.width;//top right
        m_dvSubQuads[2].bounds.y += m_dvSubQuads[2].bounds.height;//bottom left

        m_dvSubQuads[3].bounds.x += m_dvSubQuads[3].bounds.width;//bottom right
        m_dvSubQuads[3].bounds.y += m_dvSubQuads[3].bounds.height;//bottom right

        for (auto& it : m_dvSubQuads) {
            if (it.covers(Ne.position)) it.insert(Ne);
        }
        // pass the currently owned objects too
        for (size_t i = 0; i < m_dvElements.size(); ++i) {
            //for (auto& subQuad : m_vdSubQuads) {
            for (int si = 0; si < m_dvSubQuads.size(); ++si) {
                if (m_dvSubQuads[si].covers( m_dvAllElements[m_dvElements[i]].position) ) {
                    //std::cout <<
                    m_dvSubQuads[si].insert(m_dvElements[i]);
                    break;
                }
            }
        }
    }
    void splitIfNeededRecursive(const size_t elementID) {
        if (m_dvElements.size()+1 > m_iMaxElements) {
            split(elementID);
            //m_dvElements.clear();
            return;
        }
        if (m_bIsSplit) for (int i = 0; i < m_iMaxElements; ++i) {
            m_dvSubQuads[i].splitIfNeededRecursive(elementID);
        }
    }
    const Quad& findContainer(const Vector3& position, size_t depth=0) {
        if (depth > 20) return *this;
        if (m_bIsSplit) {
            for (const auto& subQuad : m_dvSubQuads) {
                if (subQuad.covers(position)) return subQuad.findContainer(position, depth+1);
            }
        }
        return *this;
    }
};

template <typename T>
class QuadTree {
    size_t m_iMaxElementsPerQuad;
    std::vector<QuadElement<T>> m_dvElements;;
    Quad<T> rootQuad;
public:
    QuadTree(const size_t maxElements, float width, float height)
        : m_iMaxElementsPerQuad(maxElements), rootQuad(m_dvElements, maxElements, {0, 0, width, height}) {

    }
    void insert(T element) {
        rootQuad.insert(m_dvElements.size());
        m_dvElements.push_back(element);
    }
};

#endif //QUADTREE_QUADTREE2D_HPP
