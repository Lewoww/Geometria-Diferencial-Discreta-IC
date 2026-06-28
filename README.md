# ProjetoSurfaces

Visualizador 3D de Malhas com Estrutura Half-Edge

Este projeto é um visualizador 3D interativo para malhas triangulares, implementado em C++ com OpenGL (GLFW) e estrutura de dados Half-Edge. Ele permite carregar, visualizar e inspecionar superfícies 3D, como o famoso "teapot" (bule de chá), com navegação por câmera e sombreamento simples.

## Funcionalidades

- **Carregamento de malhas**: Suporte a arquivos de texto com vértices e faces (ex: `teapot.txt`).
- **Estrutura Half-Edge**: Representação eficiente para operações topológicas e navegação em malhas.
- **Navegação 3D**: Controle de câmera com teclado e mouse (translação, rotação, zoom).
- **Sombreamento**: Cores das faces calculadas conforme a posição de uma fonte de luz.
- **Eixos de referência**: Exibição dos eixos X (vermelho), Y (verde) e Z (azul).

## Controles

- **W/A/S/D**: Mover a câmera para frente/esquerda/trás/direita
- **Mouse (arrastar)**: Rotacionar a câmera
- **Scroll do mouse**: Zoom in/out
- **Setas do teclado**: Rotacionar a câmera
- **Espaço/Q/E/Shift**: Subir/descer a câmera
- **ESC**: Fechar o programa

## Como usar

1. **Pré-requisitos**:
   - Visual Studio 2019/2022 ou g++/clang++ com suporte a C++14
   - GLFW e OpenGL instalados

2. **Compilação**:
   - Abra o projeto no Visual Studio e compile normalmente.
   - Ou use um comando similar:
     ```sh
     g++ -std=c++14 -o ProjetoSurfaces main.cpp MeshHE.cpp FaceHE.cpp HalfEdge.cpp Vertex3d.cpp Point3d.cpp dividing.cpp -lglfw -lGL -ldl -lpthread
     ```

3. **Executando**:
   - Coloque um arquivo de malha (ex: `teapot.txt`) na mesma pasta do executável.
   - Execute o programa. A janela será aberta mostrando a malha.

4. **Personalização**:
   - Para usar outro arquivo, altere o vetor `candidates` em `main.cpp` para incluir o caminho desejado.

## Estrutura dos arquivos de malha

O formato esperado é:
```
v x y z
v x y z
...
f i1 i2 i3
f i1 i2 i3
...
```
Exemplo:
```
v 0.0 0.0 0.0
v 1.0 0.0 0.0
v 0.0 1.0 0.0
f 1 2 3
```

## Exemplo de execução

Veja abaixo uma imagem da aplicação em funcionamento:

![Demonstração do Visualizador 3D](docs/screenshot.png)

## Estrutura do Projeto

- `main.cpp` — Loop principal, entrada do usuário, renderização
- `MeshHE.h/cpp` — Estrutura de dados Half-Edge
- `FaceHE.h/cpp`, `HalfEdge.h/cpp` — Elementos da estrutura
- `Vertex3d.h/cpp`, `Point3d.h/cpp`, `dividing.h/cpp` — Representação geométrica
- `teapot.txt` — Exemplo de malha

## Dicas

- Se a janela fechar imediatamente, verifique se o arquivo da malha existe e está no formato correto.
- Use o console para mensagens de erro e status.
- Para adicionar novas funcionalidades (ex: exportação, seleção de faces, shaders), edite os arquivos correspondentes.

---

Desenvolvido para fins didáticos e experimentação com estruturas de dados geométricas.

