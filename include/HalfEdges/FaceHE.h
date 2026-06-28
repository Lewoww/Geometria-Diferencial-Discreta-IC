#pragma once

#include "HalfEdge.h"

class FaceHE {
private:
    HalfEdge* halfEdge; // Uma half-edge pertencente a esta face

    float r, g, b;

public:
    // Construtor
    FaceHE(HalfEdge* he = nullptr, float red = 0.8f, float green = 0.8f, float blue = 0.8f);

    // Getters
    HalfEdge* getHalfEdge() const;
    float get_r() const;
    float get_g() const;
    float get_b() const;

    // Setters
    void setHalfEdge(HalfEdge* he);
    void setColor(float red, float green, float blue);
};
