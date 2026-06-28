#ifndef HALFEDGE_H
#define HALFEDGE_H


class Vertex3d;
class FaceHE;
class HalfEdge {
public:
    Vertex3d* vertex;

    HalfEdge* pair;

    FaceHE* face;

    HalfEdge* next;


    HalfEdge() : vertex(nullptr), pair(nullptr), face(nullptr), next(nullptr) {}
};

#endif