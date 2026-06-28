/*#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm> // Para std::min/max

#include "Vertex3d.h"
#include "TriangleFace.h"
#include "Mesh.h"

using namespace std;

// --- Variáveis Globais e Callbacks (sem alterações) ---
GLFWwindow* window;
float cameraX = 0.0f, cameraY = 0.0f, cameraZ = 5.0f; // Posição inicial da câmera
float cameraYaw = 0.0f, cameraPitch = 0.0f;
float cameraSpeed = 0.1f, rotationSpeed = 1.5f;
bool keys[1024];
bool mousePressed = false;
double lastX = 400, lastY = 300;
float sensitivity = 0.1f;
const float MIN_ZOOM = 0.01f;  // O mais perto que a câmera pode chegar do objeto
const float MAX_ZOOM = 100.0f; // O mais longe que a câmera pode ir

static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            mousePressed = true;
            glfwGetCursorPos(window, &lastX, &lastY);
        }
        else if (action == GLFW_RELEASE) {
            mousePressed = false;
        }
    }
}

static void cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
    if (mousePressed) {
        float xoffset = xpos - lastX;
        float yoffset = lastY - ypos;
        lastX = xpos;
        lastY = ypos;
        cameraYaw += xoffset * sensitivity;
        cameraPitch -= yoffset * sensitivity;
        if (cameraPitch > 89.0f) cameraPitch = 89.0f;
        if (cameraPitch < -89.0f) cameraPitch = -89.0f;
    }
}

static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    float zoomSpeed = 0.5f;

    cameraZ -= yoffset * zoomSpeed;

    if (cameraZ < MIN_ZOOM) {
        cameraZ = MIN_ZOOM;
    }

    if (cameraZ > MAX_ZOOM) {
        cameraZ = MAX_ZOOM;
    }
}
static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    if (key >= 0 && key < 1024) {
        if (action == GLFW_PRESS) keys[key] = true;
        else if (action == GLFW_RELEASE) keys[key] = false;
    }
}

static void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

// --- Funções de Lógica e Renderização ---

static void processInput() {
    float moveX = 0.0f, moveZ = 0.0f;
    if (keys[GLFW_KEY_W]) moveZ = -1.0f;
    if (keys[GLFW_KEY_S]) moveZ = 1.0f;
    if (keys[GLFW_KEY_A]) moveX = -1.0f;
    if (keys[GLFW_KEY_D]) moveX = 1.0f;
    if (keys[GLFW_KEY_SPACE] || keys[GLFW_KEY_Q]) cameraY -= cameraSpeed;
    if (keys[GLFW_KEY_LEFT_SHIFT] || keys[GLFW_KEY_E]) cameraY += cameraSpeed;
    if (keys[GLFW_KEY_LEFT])
        cameraYaw += rotationSpeed;
    if (keys[GLFW_KEY_RIGHT])
        cameraYaw -= rotationSpeed;
    if (keys[GLFW_KEY_UP])
        cameraPitch += rotationSpeed;
    if (keys[GLFW_KEY_DOWN])
        cameraPitch -= rotationSpeed;

    // Converte rotação para radianos para usar com sin/cos
    float yawRad = cameraYaw * (3.14159f / 180.0f);

    // Movimento relativo à direção da câmera
    cameraX += (moveX * cos(yawRad) - moveZ * sin(yawRad)) * cameraSpeed;
    cameraZ += (moveX * sin(yawRad) + moveZ * cos(yawRad)) * cameraSpeed;
}

void loadMeshFromFile(const string& filename, Mesh& mesh) {
    ifstream infile(filename);
    if (!infile.is_open()) {
        cerr << "Erro ao abrir o arquivo: " << filename << endl;
        return;
    }

    mesh.clear(); // Limpa dados de uma malha anterior


    vector<string> vertex_lines;
    vector<string> face_lines;
    string line;
    while (getline(infile, line)) {
        if (line.rfind("v ", 0) == 0) { // Checa se a linha começa com "v "
            vertex_lines.push_back(line);
        }
        else if (line.rfind("f ", 0) == 0) { // Checa se a linha começa com "f "
            face_lines.push_back(line);
        }
    }

    for (const auto& v_line : vertex_lines) {
        stringstream ss(v_line);
        string type;
        double x, y, z;
        ss >> type >> x >> y >> z;
        mesh.addVertex(Vertex3d("", x, y, z));
    }

    for (const auto& f_line : face_lines) {
        stringstream ss(f_line);
        string type;

        string v1_str, v2_str, v3_str;
        ss >> type >> v1_str >> v2_str >> v3_str;

        size_t i1 = stoull(v1_str);
        size_t i2 = stoull(v2_str);
        size_t i3 = stoull(v3_str);

        mesh.addFace(i1 - 1, i2 - 1, i3 - 1);
    }
    infile.close();
}

void calculateFaceShading(Mesh& mesh, const Vertex3d& lightPosition) {

    for (TriangleFace& face : mesh.getFaces()) {

        // Pega os vértices reais da malha
        const Vertex3d& v1 = mesh.getVertex(face.get_v1_idx());
        const Vertex3d& v2 = mesh.getVertex(face.get_v2_idx());
        const Vertex3d& v3 = mesh.getVertex(face.get_v3_idx());

        // --- Início da sua lógica original, agora adaptada ---
        Vertex3d u(v2.getX() - v1.getX(), v2.getY() - v1.getY(), v2.getZ() - v1.getZ());
        Vertex3d v(v3.getX() - v1.getX(), v3.getY() - v1.getY(), v3.getZ() - v1.getZ());

        // Vetor normal da face (produto vetorial)
        Vertex3d p(u.getY() * v.getZ() - u.getZ() * v.getY(), u.getZ() * v.getX() - u.getX() * v.getZ(), u.getX() * v.getY() - u.getY() * v.getX());

        // Vetor do vértice da face até a posição da luz
        Vertex3d w(lightPosition.getX() - v1.getX(), lightPosition.getY() - v1.getY(), lightPosition.getZ() - v1.getZ());

        // Inverter o normal pode ser necessário dependendo da ordem dos vértices (winding order)
        p.setX(p.getX() * dividing(-1));
        p.setY(p.getY() * dividing(-1));
        p.setZ(p.getZ() * dividing(-1));

        float prod = (p.getX() * w.getX() + p.getY() * w.getY() + p.getZ() * w.getZ()).calculate();

        float normP = sqrt((p.getX() * p.getX() + p.getY() * p.getY() + p.getZ() * p.getZ()).calculate());
        float normW = sqrt((w.getX() * w.getX() + w.getY() * w.getY() + w.getZ() * w.getZ()).calculate());

        float cos_PW = 0.0f;
        if (normP > 0 && normW > 0) {
            cos_PW = prod / (normP * normW);
        }

        // Lógica de coloração baseada no cosseno do ângulo
        float r = 0, g = 0, b = 0; // Renomeado 'k' para 'b'
        float qcgraus = sqrt(2.0f) / 2.0f; // cos(45 graus)

        if (cos_PW >= qcgraus) { // Ângulo entre 0 e 45 graus
            float ratio = (cos_PW - qcgraus) / (1.0f - qcgraus);
            r = ratio;
            g = 1.0f;
            b = ratio;
        }
        else if (cos_PW > 0) {
            r = 0.0f;
            g = cos_PW / qcgraus;
            b = 0.0f;
        }

        // Atualiza a cor da face
        face.setColor(r, g, b);
        // --- Fim da sua lógica original ---
    }
}

// Função de normalização (sem alterações, já estava correta)
static void normalizeMesh(Mesh& mesh) {
    vector<Vertex3d>& verts = mesh.getVertices(); // Pega referência não-constante
    if (verts.empty()) return;

    float minX = verts[0].getX().calculate(), maxX = minX;
    float minY = verts[0].getY().calculate(), maxY = minY;
    float minZ = verts[0].getZ().calculate(), maxZ = minZ;

    for (const auto& v : verts) {
        float x = v.getX().calculate();
        float y = v.getY().calculate();
        float z = v.getZ().calculate();
        minX = std::min(minX, x); maxX = std::max(maxX, x);
        minY = std::min(minY, y); maxY = std::max(maxY, y);
        minZ = std::min(minZ, z); maxZ = std::max(maxZ, z);
    }

    float centerX = (minX + maxX) / 2.0f;
    float centerY = (minY + maxY) / 2.0f;
    float centerZ = (minZ + maxZ) / 2.0f;

    float maxDim = std::max({ maxX - minX, maxY - minY, maxZ - minZ });
    float scale = (maxDim > 0) ? (2.0f / maxDim) : 1.0f;

    for (auto& v : verts) {
        float x = (v.getX().calculate() - centerX) * scale;
        float y = (v.getY().calculate() - centerY) * scale;
        float z = (v.getZ().calculate() - centerZ) * scale;
        v.setX(x);
        v.setY(y);
        v.setZ(z);
    }
}

static void drawAxes() {
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    // X Vermelho
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(-10.0f, 0.0f, 0.0f);
    glVertex3f(10.0f, 0.0f, 0.0f);
    // Y Verde
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, -10.0f, 0.0f);
    glVertex3f(0.0f, 10.0f, 0.0f);
    // Z Azul
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.0f, -10.0f);
    glVertex3f(0.0f, 0.0f, 10.0f);
    glEnd();
}

static void drawMesh(const Mesh& mesh) {
    glBegin(GL_TRIANGLES);
    for (const auto& face : mesh.getFaces()) {

        size_t index1 = face.get_v1_idx();
        size_t index2 = face.get_v2_idx();
        size_t index3 = face.get_v3_idx();

        const Vertex3d& p1 = mesh.getVertex(index1);
        const Vertex3d& p2 = mesh.getVertex(index2);
        const Vertex3d& p3 = mesh.getVertex(index3);

        glColor3f(face.get_r(), face.get_g(), face.get_b());
        glVertex3f(p1.getX().calculate(), p1.getY().calculate(), p1.getZ().calculate());
        glVertex3f(p2.getX().calculate(), p2.getY().calculate(), p2.getZ().calculate());
        glVertex3f(p3.getX().calculate(), p3.getY().calculate(), p3.getZ().calculate());
    }
    glEnd();
}


int main() {
    if (!glfwInit()) return -1;

    window = glfwCreateWindow(1280, 720, "Visualizador 3D - Geometria Discreta", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, key_callback);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetScrollCallback(window, scroll_callback);

    glEnable(GL_DEPTH_TEST);

    Mesh minhaMalha("teapot");
    // tenta localizar o arquivo teapot em alguns caminhos comuns do workspace
    auto findMeshFile = [](const vector<string>& candidates)->string {
        for (const auto& p : candidates) {
            ifstream f(p);
            if (f.is_open()) {
                f.close();
                return p;
            }
        }
        return string();
    };

    vector<string> candidates = {
        "teapot.txt",
        "C:/Users/leois/Downloads/teapot.txt",
        "..\\..\\..\\..\\..\\Downloads\\Geometria-Diferencial-Discreta-3D-main\\teapot.txt"
    };

    string meshPath = findMeshFile(candidates);
    if (meshPath.empty()) {
        cerr << "Arquivo teapot não encontrado nos caminhos padrão. Informe o caminho correto." << endl;
    } else {
        cout << "Carregando malha de: " << meshPath << endl;
        loadMeshFromFile(meshPath, minhaMalha);

        if (minhaMalha.getVertexCount() > 0) {
            normalizeMesh(minhaMalha);
            Vertex3d pontoDeLuz("", 0, 10, 20); // Define a posição da luz
            calculateFaceShading(minhaMalha, pontoDeLuz);

            cout << "Malha '" << minhaMalha.getName() << "' carregada." << endl;
            cout << "Vertices: " << minhaMalha.getVertexCount() << endl;
            cout << "Faces: " << minhaMalha.getFaceCount() << endl;
        } else {
            cerr << "Falha ao ler vértices da malha." << endl;
        }
    }

    cout << "Iniciando loop de renderização..." << endl;

    while (!glfwWindowShouldClose(window)) {
        // Lógica de update
        processInput();

        // Setup da câmera e projeção a cada frame
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        float aspect = (float)width / (float)height;
        float near = 0.1f, far = 100.0f, fov = 45.0f;
        float top = tan(fov * 0.5f * 3.14159f / 180.0f) * near;
        float right = top * aspect;
        glFrustum(-right, right, -top, top, near, far);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glTranslatef(-cameraX, -cameraY, -cameraZ);
        glRotatef(cameraPitch, 1.0f, 0.0f, 0.0f);
        glRotatef(cameraYaw, 0.0f, 1.0f, 0.0f);

        drawAxes();
        // desenha a malha carregada do arquivo
        drawMesh(minhaMalha);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
*/

// ------------------- Versão ativa usando Half-Edge -------------------

#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>

#include "Vertex3d.h"
#include "HalfEdge.h"
#include "FaceHE.h"
#include "MeshHE.h"

using namespace std;

// Globals (kept similar to the commented original)
GLFWwindow* window_he;
float cameraX_he = 0.0f, cameraY_he = 0.0f, cameraZ_he = 5.0f;
float cameraYaw_he = 0.0f, cameraPitch_he = 0.0f;
float cameraSpeed_he = 0.1f, rotationSpeed_he = 1.5f;
bool keys_he[1024];
bool mousePressed_he = false;
double lastX_he = 400, lastY_he = 300;
float sensitivity_he = 0.1f;
const float MIN_ZOOM_HE = 0.01f;
const float MAX_ZOOM_HE = 100.0f;

// GLFW error callback for diagnostics
static void glfw_error_callback(int error, const char* description) {
    cerr << "GLFW Error (" << error << "): " << (description ? description : "(null)") << endl;
}

static void mouse_button_callback_he(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            mousePressed_he = true;
            glfwGetCursorPos(window, &lastX_he, &lastY_he);
        }
        else if (action == GLFW_RELEASE) {
            mousePressed_he = false;
        }
    }
}

static void cursor_position_callback_he(GLFWwindow* window, double xpos, double ypos) {
    if (mousePressed_he) {
        float xoffset = xpos - lastX_he;
        float yoffset = lastY_he - ypos;
        lastX_he = xpos;
        lastY_he = ypos;
        cameraYaw_he += xoffset * sensitivity_he;
        cameraPitch_he -= yoffset * sensitivity_he;
        if (cameraPitch_he > 89.0f) cameraPitch_he = 89.0f;
        if (cameraPitch_he < -89.0f) cameraPitch_he = -89.0f;
    }
}

static void scroll_callback_he(GLFWwindow* window, double xoffset, double yoffset)
{
    float zoomSpeed = 0.5f;
    cameraZ_he -= yoffset * zoomSpeed;
    if (cameraZ_he < MIN_ZOOM_HE) cameraZ_he = MIN_ZOOM_HE;
    if (cameraZ_he > MAX_ZOOM_HE) cameraZ_he = MAX_ZOOM_HE;
}

static void key_callback_he(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    if (key >= 0 && key < 1024) {
        if (action == GLFW_PRESS) keys_he[key] = true;
        else if (action == GLFW_RELEASE) keys_he[key] = false;
    }
}

static void framebuffer_size_callback_he(GLFWwindow* window, int width, int height) {
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);
}

static void processInput_he() {
    float moveX = 0.0f, moveZ = 0.0f;
    if (keys_he[GLFW_KEY_W]) moveZ = -1.0f;
    if (keys_he[GLFW_KEY_S]) moveZ = 1.0f;
    if (keys_he[GLFW_KEY_A]) moveX = -1.0f;
    if (keys_he[GLFW_KEY_D]) moveX = 1.0f;
    if (keys_he[GLFW_KEY_SPACE] || keys_he[GLFW_KEY_Q]) cameraY_he -= cameraSpeed_he;
    if (keys_he[GLFW_KEY_LEFT_SHIFT] || keys_he[GLFW_KEY_E]) cameraY_he += cameraSpeed_he;
    if (keys_he[GLFW_KEY_LEFT]) cameraYaw_he += rotationSpeed_he;
    if (keys_he[GLFW_KEY_RIGHT]) cameraYaw_he -= rotationSpeed_he;
    if (keys_he[GLFW_KEY_UP]) cameraPitch_he += rotationSpeed_he;
    if (keys_he[GLFW_KEY_DOWN]) cameraPitch_he -= rotationSpeed_he;

    float yawRad = cameraYaw_he * (3.14159f / 180.0f);
    cameraX_he += (moveX * cos(yawRad) - moveZ * sin(yawRad)) * cameraSpeed_he;
    cameraZ_he += (moveX * sin(yawRad) + moveZ * cos(yawRad)) * cameraSpeed_he;
}

// Leitura direta para MeshHE
void loadMeshHEFromFile(const string& filename, MeshHE& mesh) {
    ifstream infile(filename);
    if (!infile.is_open()) {
        cerr << "Erro ao abrir o arquivo: " << filename << endl;
        return;
    }

    mesh.clear();

    vector<string> vertex_lines;
    vector<string> face_lines;
    string line;
    while (getline(infile, line)) {
        if (line.rfind("v ", 0) == 0) vertex_lines.push_back(line);
        else if (line.rfind("f ", 0) == 0) face_lines.push_back(line);
    }

    // Reserve capacity to avoid pointer invalidation in halfEdges and vectors
    size_t vcount = vertex_lines.size();
    size_t fcount = face_lines.size();
    if (vcount || fcount) {
        // each face creates up to 3 half-edges
        mesh.reserve(vcount, fcount * 3, fcount);
    }

    for (const auto& v_line : vertex_lines) {
        stringstream ss(v_line);
        string type;
        double x, y, z;
        ss >> type >> x >> y >> z;
        mesh.addVertex(Vertex3d("", x, y, z));
    }

    for (const auto& f_line : face_lines) {
        stringstream ss(f_line);
        string type;
        string v1_str, v2_str, v3_str;
        ss >> type >> v1_str >> v2_str >> v3_str;
        size_t i1 = stoull(v1_str);
        size_t i2 = stoull(v2_str);
        size_t i3 = stoull(v3_str);
        mesh.addFace(i1 - 1, i2 - 1, i3 - 1);
    }
}

// Normalização para MeshHE
static void normalizeMeshHE(MeshHE& mesh) {
    vector<Vertex3d>& verts = mesh.getVertices();
    if (verts.empty()) return;

    float minX = verts[0].getX().calculate(), maxX = minX;
    float minY = verts[0].getY().calculate(), maxY = minY;
    float minZ = verts[0].getZ().calculate(), maxZ = minZ;

    for (const auto& v : verts) {
        float x = v.getX().calculate();
        float y = v.getY().calculate();
        float z = v.getZ().calculate();
        minX = std::min(minX, x); maxX = std::max(maxX, x);
        minY = std::min(minY, y); maxY = std::max(maxY, y);
        minZ = std::min(minZ, z); maxZ = std::max(maxZ, z);
    }

    float centerX = (minX + maxX) / 2.0f;
    float centerY = (minY + maxY) / 2.0f;
    float centerZ = (minZ + maxZ) / 2.0f;

    float maxDim = std::max({ maxX - minX, maxY - minY, maxZ - minZ });
    float scale = (maxDim > 0) ? (2.0f / maxDim) : 1.0f;

    for (auto& v : verts) {
        float x = (v.getX().calculate() - centerX) * scale;
        float y = (v.getY().calculate() - centerY) * scale;
        float z = (v.getZ().calculate() - centerZ) * scale;
        v.setX(x);
        v.setY(y);
        v.setZ(z);
    }
}

// Sombreamento baseado em half-edge
static void calculateFaceShadingHE(MeshHE& mesh, const Vertex3d& lightPosition) {
    for (FaceHE& face : mesh.getFacesHE()) {
        HalfEdge* he1 = face.getHalfEdge();
        if (!he1) continue;
        HalfEdge* he2 = he1->next;
        HalfEdge* he3 = (he2 ? he2->next : nullptr);
        if (!he2 || !he3) continue;

        const Vertex3d* v1 = he1->vertex;
        const Vertex3d* v2 = he2->vertex;
        const Vertex3d* v3 = he3->vertex;
        if (!v1 || !v2 || !v3) continue;

        float ux = v2->getX().calculate() - v1->getX().calculate();
        float uy = v2->getY().calculate() - v1->getY().calculate();
        float uz = v2->getZ().calculate() - v1->getZ().calculate();

        float vx = v3->getX().calculate() - v1->getX().calculate();
        float vy = v3->getY().calculate() - v1->getY().calculate();
        float vz = v3->getZ().calculate() - v1->getZ().calculate();

        float nx = uy * vz - uz * vy;
        float ny = uz * vx - ux * vz;
        float nz = ux * vy - uy * vx;

        float lx = lightPosition.getX().calculate() - v1->getX().calculate();
        float ly = lightPosition.getY().calculate() - v1->getY().calculate();
        float lz = lightPosition.getZ().calculate() - v1->getZ().calculate();

        float dot = nx * lx + ny * ly + nz * lz;
        float normN = sqrt(nx * nx + ny * ny + nz * nz);
        float normL = sqrt(lx * lx + ly * ly + lz * lz);

        float cosAngle = 0.0f;
        if (normN > 1e-6f && normL > 1e-6f) cosAngle = dot / (normN * normL);
        float intensity = std::max(0.0f, cosAngle);

        face.setColor(intensity, intensity, intensity);
    }
}

static void drawAxes_he() {
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3f(1.0f, 0.0f, 0.0f); glVertex3f(-10.0f, 0.0f, 0.0f); glVertex3f(10.0f, 0.0f, 0.0f);
    glColor3f(0.0f, 1.0f, 0.0f); glVertex3f(0.0f, -10.0f, 0.0f); glVertex3f(0.0f, 10.0f, 0.0f);
    glColor3f(0.0f, 0.0f, 1.0f); glVertex3f(0.0f, 0.0f, -10.0f); glVertex3f(0.0f, 0.0f, 10.0f);
    glEnd();
}

// Desenha usando a estrutura half-edge
static void drawMeshHE(const MeshHE& mesh) {
    glBegin(GL_TRIANGLES);
    for (const auto& face : mesh.getFacesHE()) {
        const HalfEdge* he1 = face.getHalfEdge();
        if (!he1) continue;
        const HalfEdge* he2 = he1->next;
        const HalfEdge* he3 = (he2 ? he2->next : nullptr);
        if (!he2 || !he3) continue;
        const Vertex3d* v1 = he1->vertex;
        const Vertex3d* v2 = he2->vertex;
        const Vertex3d* v3 = he3->vertex;
        if (!v1 || !v2 || !v3) continue;

        glColor3f(face.get_r(), face.get_g(), face.get_b());
        glVertex3f(v1->getX().calculate(), v1->getY().calculate(), v1->getZ().calculate());
        glVertex3f(v2->getX().calculate(), v2->getY().calculate(), v2->getZ().calculate());
        glVertex3f(v3->getX().calculate(), v3->getY().calculate(), v3->getZ().calculate());
    }
    glEnd();
}

int main_he_to_replace_original_main() {
    glfwSetErrorCallback(glfw_error_callback);

    if (!glfwInit()) return -1;

    window_he = glfwCreateWindow(1280, 720, "Visualizador 3D - HalfEdge (substituto)", nullptr, nullptr);
    if (!window_he) { glfwTerminate(); return -1; }

    glfwMakeContextCurrent(window_he);
    // Enable VSync for more stable timing (helps debugging)
    glfwSwapInterval(1);

    glfwSetKeyCallback(window_he, key_callback_he);
    glfwSetFramebufferSizeCallback(window_he, framebuffer_size_callback_he);
    glfwSetMouseButtonCallback(window_he, mouse_button_callback_he);
    glfwSetCursorPosCallback(window_he, cursor_position_callback_he);
    glfwSetScrollCallback(window_he, scroll_callback_he);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    MeshHE minhaMalhaHE("teapot_he");

    auto findMeshFile = [](const vector<string>& candidates)->string {
        for (const auto& p : candidates) {
            ifstream f(p);
            if (f.is_open()) { f.close(); return p; }
        }
        return string();
    };

    vector<string> candidates = { "teapot.txt", "teste.txt", "C:/Users/leois/Downloads/teapot.txt" };
    string meshPath = findMeshFile(candidates);
    if (meshPath.empty()) {
        cerr << "Arquivo teapot não encontrado." << endl;
    } else {
        cout << "Carregando (HE) de: " << meshPath << endl;
        loadMeshHEFromFile(meshPath, minhaMalhaHE);
        if (!minhaMalhaHE.getVertices().empty()) {
            normalizeMeshHE(minhaMalhaHE);
            Vertex3d light("", 0, 10, 20);
            calculateFaceShadingHE(minhaMalhaHE, light);
            cout << "Vertices: " << minhaMalhaHE.getVertices().size() << " Faces: " << minhaMalhaHE.getFaces().size() << endl;
        } else {
            cerr << "Malha HE vazia apos carregamento." << endl;
        }
    }

    cout << "Entrou no loop de renderizacao." << endl;

    int frameCount = 0; // diagnostics
    try {
        while (!glfwWindowShouldClose(window_he)) {
            processInput_he();
            int width, height; glfwGetFramebufferSize(window_he, &width, &height);
            if (height == 0) height = 1;
            glViewport(0,0,width,height);

            glMatrixMode(GL_PROJECTION); glLoadIdentity();
            float aspect = (float)width / (float)height; float near = 0.1f, far = 100.0f, fov = 45.0f;
            float top = tan(fov * 0.5f * 3.14159f / 180.0f) * near; float right = top * aspect;
            glFrustum(-right, right, -top, top, near, far);

            glMatrixMode(GL_MODELVIEW); glLoadIdentity();
            glClearColor(0.1f,0.1f,0.15f,1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            glTranslatef(-cameraX_he, -cameraY_he, -cameraZ_he);
            glRotatef(cameraPitch_he, 1.0f, 0.0f, 0.0f);
            glRotatef(cameraYaw_he, 0.0f, 1.0f, 0.0f);

            drawAxes_he();

            // Only draw mesh if it has vertices and faces
            if (!minhaMalhaHE.getVertices().empty() && !minhaMalhaHE.getFaces().empty()) {
                drawMeshHE(minhaMalhaHE);
            }

            glfwSwapBuffers(window_he);
            glfwPollEvents();

            // simple diagnostics: every 120 frames print something
            frameCount++;
            if ((frameCount & 0x7F) == 0) {
                GLenum err = glGetError();
                if (err != GL_NO_ERROR) cerr << "OpenGL error: " << err << "\n";
                cout << "Frame " << frameCount << " running...\n";
            }
        }
    } catch (const std::exception& ex) {
        cerr << "Exception caught in main loop: " << ex.what() << endl;
    } catch (...) {
        cerr << "Unknown exception caught in main loop." << endl;
    }

    glfwDestroyWindow(window_he);
    glfwTerminate();
    return 0;
}

// Keep the original main symbol name to avoid changing build settings.
int main() {
    return main_he_to_replace_original_main();
}
