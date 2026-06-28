#include "Curve3d.h"
#include <cmath>
#include <iostream>

// Construtor
Curve3d::Curve3d() : scaleX(1.0f), scaleY(1.0f), scaleZ(1.0f) {}

// Getters
const std::vector<Edge3d>& Curve3d::getEdges() const {
    return edges;
}

// Manipulação de arestas
void Curve3d::addEdge(const Edge3d& edge) {
    edges.push_back(edge);
}

void Curve3d::removeEdge(size_t index) {
    if (index < edges.size())
        edges.erase(edges.begin() + index);
}

void Curve3d::replaceEdge(size_t index, const Edge3d& newEdge) {
    if (index < edges.size())
        edges[index] = newEdge;
}

size_t Curve3d::getNumEdges() const {
    return edges.size();
}

bool Curve3d::isEmpty() const {
    return edges.empty();
}

// Último vértice da curva
Vertex3d Curve3d::getLastVertex() const {
    if (!edges.empty()) {
        return edges.back().getP2();
    }
    return Vertex3d();
}

// Escala
void Curve3d::setScale(float x, float y, float z) {
    scaleX = x;
    scaleY = y;
    scaleZ = z;
}

// Cálculo de curvatura simples (heurístico) entre 3 pontos consecutivos
float Curve3d::calculateCurvature(int index) {
    if (index <= 0 || index >= (int)edges.size() - 1)
        return 0.0f;

    Vertex3d a = edges[index - 1].getP1();
    Vertex3d b = edges[index - 1].getP2();  // == edges[index].getP1()
    Vertex3d c = edges[index].getP2();

    // Vetores AB e BC
    double abx = b.getX().calculate() - a.getX().calculate();
    double aby = b.getY().calculate() - a.getY().calculate();
    double abz = b.getZ().calculate() - a.getZ().calculate();

    double bcx = c.getX().calculate() - b.getX().calculate();
    double bcy = c.getY().calculate() - b.getY().calculate();
    double bcz = c.getZ().calculate() - b.getZ().calculate();

    // Produto vetorial para área do triângulo
    double crossX = aby * bcz - abz * bcy;
    double crossY = abz * bcx - abx * bcz;
    double crossZ = abx * bcy - aby * bcx;

    double crossNorm = std::sqrt(crossX * crossX + crossY * crossY + crossZ * crossZ);
    double abNorm = std::sqrt(abx * abx + aby * aby + abz * abz);
    double bcNorm = std::sqrt(bcx * bcx + bcy * bcy + bcz * bcz);

    // Fórmula da curvatura: K = 2A / (|AB| * |BC| * |AC|)
    double acx = c.getX().calculate() - a.getX().calculate();
    double acy = c.getY().calculate() - a.getY().calculate();
    double acz = c.getZ().calculate() - a.getZ().calculate();
    double acNorm = std::sqrt(acx * acx + acy * acy + acz * acz);

    double curvature = (2 * crossNorm) / (abNorm * bcNorm * acNorm + 1e-6); // evitar divisão por zero
    return static_cast<float>(curvature);
}

// Desenho (placeholder para OpenGL)
void Curve3d::draw(const std::vector<Vertex3d>& vertices, bool isDragging, bool isClosed) const {
    // Aqui você pode usar glBegin(GL_LINES), glVertex3f(...), glEnd() etc.
    // Essa função é chamada pelo seu Renderer3d
    std::cout << "Desenhando curva 3D com " << edges.size() << " arestas." << std::endl;
}
