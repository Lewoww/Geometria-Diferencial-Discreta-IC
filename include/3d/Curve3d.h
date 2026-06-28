#ifndef CURVE3D_H
#define CURVE3D_H

#include "Edge3d.h"
#include <vector>
#include <GLFW/glfw3.h>

class Curve3d {
private:
    std::vector<Edge3d> edges;
    float scaleX;
    float scaleY;
    float scaleZ;

public:
    // Construtor
    Curve3d();

    // Métodos auxiliares
    const std::vector<Edge3d>& getEdges() const;
    void addEdge(const Edge3d& edge);
    void removeEdge(size_t index);
    void replaceEdge(size_t index, const Edge3d& newEdge);
    size_t getNumEdges() const;
    bool isEmpty() const;

    void setScale(float x, float y, float z);

    float calculateCurvature(int index);  // Exemplo: entre 3 vértices consecutivos, estimar curvatura
    Vertex3d getLastVertex() const;

    void draw(const std::vector<Vertex3d>& vertices, bool isDragging, bool isClosed) const;
};

#endif // CURVE3D_H
