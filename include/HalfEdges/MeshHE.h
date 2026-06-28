#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include <utility>
#include "Vertex3d.h"
#include "HalfEdge.h"
#include "FaceHE.h"
#include <utility>     // std::pair
#include <functional>  // std::hash
using namespace std;


namespace std {
    template <>
    struct hash<std::pair<size_t, size_t>> {
        size_t operator()(const std::pair<size_t, size_t>& p) const {
            // Combina os dois hashes de forma segura
            return std::hash<size_t>()(p.first) ^ (std::hash<size_t>()(p.second) << 1);
        }
    };
}


class MeshHE {
private:
    string objectName;

    vector<Vertex3d> vertices;
    vector<HalfEdge> halfEdges;
    vector<FaceHE> faces;

    // Para encontrar pairs automaticamente: (start_idx, end_idx) -> HalfEdge*
    unordered_map<pair<size_t, size_t>, HalfEdge*, hash<pair<size_t, size_t>>> edgeMap;

public:
    // Construtor
    MeshHE(const string& name = "default_halfedge_mesh");

    // Inserções
    size_t addVertex(const Vertex3d& vertex);
    HalfEdge* addHalfEdge(size_t from_idx, size_t to_idx);
    void addFace(size_t v1_idx, size_t v2_idx, size_t v3_idx);

    // Reserve capacity to avoid pointer invalidation
    void reserve(size_t vertexCapacity, size_t halfEdgeCapacity, size_t faceCapacity = 0);

    // Acesso
    const string& getName() const;

    vector<Vertex3d>& getVertices();
    const vector<Vertex3d>& getVertices() const;

    vector<HalfEdge>& getHalfEdges();
    const vector<HalfEdge>& getHalfEdges() const;

    vector<FaceHE>& getFaces();
    const vector<FaceHE>& getFaces() const;

    std::vector<FaceHE>& getFacesHE();


    const std::vector<FaceHE>& getFacesHE() const;

    void clear();
};
