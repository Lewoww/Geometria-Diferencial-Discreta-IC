#include "TriangleFace.h"

// --- Construtor ---

// Utiliza a lista de inicialização de membros para atribuir os valores.
// É a forma mais eficiente e correta de inicializar membros em C++.
TriangleFace::TriangleFace(size_t index1, size_t index2, size_t index3, float red, float green, float blue)
    : v1_idx(index1),
    v2_idx(index2),
    v3_idx(index3),
    r(red),
    g(green),
    b(blue)
{
    // O corpo do construtor fica vazio, pois todo o trabalho foi feito na lista de inicialização.
}


// --- Métodos de Acesso (Getters) ---

size_t TriangleFace::get_v1_idx() const
{
    return v1_idx;
}

size_t TriangleFace::get_v2_idx() const
{
    return v2_idx;
}

size_t TriangleFace::get_v3_idx() const
{
    return v3_idx;
}

float TriangleFace::get_r() const
{
    return r;
}

float TriangleFace::get_g() const
{
    return g;
}

float TriangleFace::get_b() const
{
    return b;
}


// --- Métodos de Modificação (Setters) ---

void TriangleFace::setColor(float red, float green, float blue)
{
    this->r = red;
    this->g = green;
    this->b = blue;
}