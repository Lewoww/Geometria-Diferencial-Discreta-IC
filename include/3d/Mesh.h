#pragma once

#include <vector>
#include <string>

#include "Vertex3d.h"
#include "TriangleFace.h"

using namespace std;

class Mesh
{
private:
    string objectName;
    vector<Vertex3d> vertices;
    vector<TriangleFace> faces;

public:
    // --- Construtor ---
    Mesh(const string& name = "default_mesh");

    // --- Métodos de Construção ---
    size_t addVertex(const Vertex3d& vertex);
    void addFace(size_t v1_idx, size_t v2_idx, size_t v3_idx);

    // --- Métodos de Acesso (Getters) ---
    const string& getName() const;

    // Sobrecargas para obter o vetor de vértices
    vector<Vertex3d>& getVertices();
    const vector<Vertex3d>& getVertices() const;

    const vector<TriangleFace>& getFaces() const;
    vector<TriangleFace>& getFaces();


    Vertex3d& getVertex(size_t index);
    const Vertex3d& getVertex(size_t index) const;

    size_t getVertexCount() const;
    size_t getFaceCount() const;
    void clear();
};