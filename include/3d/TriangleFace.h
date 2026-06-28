#pragma once

#include <cstddef> // Para o tipo size_t, que é o correto para índices de vetores

class TriangleFace
{
private:
    // --- Membros de Dados ---
    size_t v1_idx;
    size_t v2_idx;
    size_t v3_idx;

    float r;
    float g;
    float b;

public:
    // --- Construtor ---

    TriangleFace(size_t index1, size_t index2, size_t index3, float red = 0.8f, float green = 0.8f, float blue = 0.8f);

    // --- Métodos de Acesso (Getters) ---

    // Retornam os índices dos vértices que compõem a face.
    size_t get_v1_idx() const;
    size_t get_v2_idx() const;
    size_t get_v3_idx() const;

    // Retornam os componentes da cor da face.
    float get_r() const;
    float get_g() const;
    float get_b() const;

    // --- Métodos de Modificação (Setters) ---

    void setColor(float red, float green, float blue);
};