#include "Mesh.h" // Incluído apenas uma vez

using namespace std;

// --- Construtor ---
Mesh::Mesh(const string& name) : objectName(name) {}

// --- Métodos de Construção ---

// ALTERADO: A função agora retorna 'size_t' para o índice do vértice adicionado.
size_t Mesh::addVertex(const Vertex3d& vertex) {
    vertices.push_back(vertex);
    return vertices.size() - 1;
}

// ALTERADO: Parâmetros mudaram de 'int' para 'size_t' para consistência.
void Mesh::addFace(size_t v1_idx, size_t v2_idx, size_t v3_idx) {
    // Adicionar uma verificação de segurança é uma boa prática
    if (v1_idx < vertices.size() && v2_idx < vertices.size() && v3_idx < vertices.size()) {
        faces.emplace_back(v1_idx, v2_idx, v3_idx);
    }
}

// --- Métodos de Acesso (Getters) ---

const string& Mesh::getName() const {
    return objectName;
}

// ADICIONADO: Versão não-constante, essencial para modificar a malha.
vector<Vertex3d>& Mesh::getVertices() {
    return vertices;
}

const vector<Vertex3d>& Mesh::getVertices() const {
    return vertices;
}

const vector<TriangleFace>& Mesh::getFaces() const {
    return faces;
}

vector<TriangleFace>& Mesh::getFaces()
{
    return faces;
}

// ADICIONADO: Versão não-constante para modificar um único vértice.
Vertex3d& Mesh::getVertex(size_t index) {
    return vertices.at(index); // .at() é mais seguro que []
}

// CORRIGIDO: Removida a duplicata e mudado para .at()
const Vertex3d& Mesh::getVertex(size_t index) const {
    return vertices.at(index); // .at() é mais seguro que []
}

// --- Métodos de Utilidade ---

// ALTERADO: Retorno mudou de 'int' para 'size_t'.
size_t Mesh::getVertexCount() const {
    return vertices.size();
}

// ALTERADO: Retorno mudou de 'int' para 'size_t'.
size_t Mesh::getFaceCount() const {
    return faces.size();
}

void Mesh::clear() {
    vertices.clear();
    faces.clear();
}