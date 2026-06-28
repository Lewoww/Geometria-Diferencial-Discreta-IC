#include "MeshHE.h"
#include <cstdlib>
#include <utility>

MeshHE::MeshHE(const std::string& name)
    : objectName(name) {}

size_t MeshHE::addVertex(const Vertex3d& vertex) {
    vertices.push_back(vertex);
    return vertices.size() - 1;
}

HalfEdge* MeshHE::addHalfEdge(size_t from_idx, size_t to_idx) {
    if (from_idx >= vertices.size() || to_idx >= vertices.size()) {
        std::cerr << "Erro: Índice de vértice inválido em addHalfEdge("
            << from_idx << ", " << to_idx << ")" << std::endl;
        return nullptr;
    }

    halfEdges.emplace_back();               // Cria um novo HalfEdge no final
    HalfEdge* he = &halfEdges.back();       // Ponteiro para o novo HalfEdge
    he->vertex = &vertices[to_idx];         // HalfEdge aponta para o vértice "destino"

    std::pair<size_t, size_t> edge = { from_idx, to_idx };
    std::pair<size_t, size_t> reversed = { to_idx, from_idx };

    edgeMap[edge] = he;

    // Tenta achar o HalfEdge oposto
    if (edgeMap.count(reversed)) {
        HalfEdge* twin = edgeMap[reversed];
        he->pair = twin;
        twin->pair = he;
    }

    return he;
}


void MeshHE::addFace(size_t v1_idx, size_t v2_idx, size_t v3_idx) {

    if (v1_idx >= vertices.size() || v2_idx >= vertices.size() || v3_idx >= vertices.size()) {
        std::cerr << "Erro: Índice de vértice fora do intervalo em addFace!" << std::endl;
        return;
    }
    // Adiciona diretamente no vetor e guarda os ponteiros
    HalfEdge* he1 = addHalfEdge(v1_idx, v2_idx); // v1 -> v2
    HalfEdge* he2 = addHalfEdge(v2_idx, v3_idx); // v2 -> v3
    HalfEdge* he3 = addHalfEdge(v3_idx, v1_idx); // v3 -> v1

    if (!he1 || !he2 || !he3) {
        std::cerr << "Erro: Half-edge inválido retornado em addFace()." << std::endl;
        return;
    }

    // Associa os vértices
    he1->vertex = &vertices[v2_idx]; // vai de v1 -> v2
    he2->vertex = &vertices[v3_idx]; // v2 -> v3
    he3->vertex = &vertices[v1_idx]; // v3 -> v1

    // Conecta sequência
    he1->next = he2;
    he2->next = he3;
    he3->next = he1;


    // Cria a nova face
    faces.emplace_back();
    FaceHE& newFace = faces.back();

    newFace.setHalfEdge(he1);
    newFace.setColor(static_cast<float>(rand()) / RAND_MAX,
        static_cast<float>(rand()) / RAND_MAX,
        static_cast<float>(rand()) / RAND_MAX);

    // Todas as half-edges da face apontam para ela
    he1->face = &newFace;
    he2->face = &newFace;
    he3->face = &newFace;

    // Salva as arestas no mapa para criar pares depois
    std::pair<size_t, size_t> e1 = { v1_idx, v2_idx };
    std::pair<size_t, size_t> e2 = { v2_idx, v3_idx };
    std::pair<size_t, size_t> e3 = { v3_idx, v1_idx };

    edgeMap[e1] = he1;
    edgeMap[e2] = he2;
    edgeMap[e3] = he3;

    // Tenta conectar com pares existentes
    auto try_pair = [&](std::pair<size_t, size_t> e, HalfEdge* current) {
        std::pair<size_t, size_t> reversed = { e.second, e.first };
        if (edgeMap.count(reversed)) {
            HalfEdge* twin = edgeMap[reversed];
            current->pair = twin;
            twin->pair = current;
        }
        };

    try_pair(e1, he1);
    try_pair(e2, he2);
    try_pair(e3, he3);
}

const std::string& MeshHE::getName() const {
    return objectName;
}

std::vector<Vertex3d>& MeshHE::getVertices() {
    return vertices;
}

const std::vector<Vertex3d>& MeshHE::getVertices() const {
    return vertices;
}

std::vector<HalfEdge>& MeshHE::getHalfEdges() {
    return halfEdges;
}

const std::vector<HalfEdge>& MeshHE::getHalfEdges() const {
    return halfEdges;
}

std::vector<FaceHE>& MeshHE::getFaces() {
    return faces;
}

const std::vector<FaceHE>& MeshHE::getFaces() const {
    return faces;
}

std::vector<FaceHE>& MeshHE::getFacesHE()
{
    return faces;
}

// NOVO MÉTODO
const std::vector<FaceHE>& MeshHE::getFacesHE() const {
    return faces;
}


void MeshHE::clear() {
    vertices.clear();
    halfEdges.clear();
    faces.clear();
    edgeMap.clear();
}

// Reserve capacities
void MeshHE::reserve(size_t vertexCapacity, size_t halfEdgeCapacity, size_t faceCapacity) {
    vertices.reserve(vertexCapacity);
    halfEdges.reserve(halfEdgeCapacity);
    faces.reserve(faceCapacity);
    edgeMap.reserve(halfEdgeCapacity * 2);
}
