#include "FaceHE.h"

// Construtor
FaceHE::FaceHE(HalfEdge* he, float red, float green, float blue)
    : halfEdge(he), r(red), g(green), b(blue) {}

// Getters
HalfEdge* FaceHE::getHalfEdge() const {
    return halfEdge;
}

float FaceHE::get_r() const {
    return r;
}

float FaceHE::get_g() const {
    return g;
}

float FaceHE::get_b() const {
    return b;
}

// Setters
void FaceHE::setHalfEdge(HalfEdge* he) {
    halfEdge = he;
}

void FaceHE::setColor(float red, float green, float blue) {
    r = red;
    g = green;
    b = blue;
}
