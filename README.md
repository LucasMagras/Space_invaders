# Space Invaders - Jogo Clássico em C++ com OpenGL

Este é um projeto de implementação do clássico jogo Space Invaders em C++, utilizando OpenGL para renderização gráfica. O jogo recria a experiência original com mecânicas aprimoradas, incluindo movimento multidirecional do jogador, sistema de vidas para invasores e jogador, colisões precisas e estados de jogo com reinício.

## Funcionalidades Princip<edit_file>
<path>README.md</path>
<content>
# Space Invaders - Implementação em C++ com OpenGL

Este é um projeto de implementação do clássico jogo Space Invaders em C++ utilizando OpenGL para renderização gráfica. O jogo recria a experiência original com melhorias, como movimento multidirecional do jogador, sistema de vidas para invasores e jogador, e estados de jogo com reinício.

## Funcionalidades Principais

### Jogabilidade
- **Jogador**: Nave controlada pelo usuário na parte inferior da tela.
  - Movimento: WASD ou setas (esquerda/direita/cima/baixo).
  - Limitação: Não sai da tela.
  - Vidas: 3 vidas, exibidas visualmente no canto inferior esquerdo.
  - Tiro: Barra de espaço, com cooldown de 0.4 segundos.

- **Invasores**: Formação de 18 invasores (3 linhas x 6 colunas).
  - Movimento: Lateral (esquerda/direita), descem ao tocar bordas.
  - Vidas: Cada invasor tem 3 vidas.
  - Tiro: Atiram aleatoriamente a cada 1 segundo.

- **Balas**:
  - Jogador: Balas maiores (20x30 pixels), velocidade para cima.
  - Invasores: Balas para baixo.
  - Remoção automática ao sair da tela.

- **Colisões**:
  - Sistema AABB (Axis-Aligned Bounding Box).
  - Balas do jogador reduzem vidas dos invasores.
  - Balas dos invasores reduzem vidas do jogador.

- **Estados de Jogo**:
  - **Jogando**: Fundo azul escuro, jogo ativo.
  - **Vitória**: Fundo verde, sprite da nave no centro.
  - **Game Over**: Fundo vermelho, sprite do invasor no centro.
  - Reinício: Pressione 'R' para reiniciar completamente.

### Visual
- Sprites para fundo, jogador, invasores e balas.
- Renderização com OpenGL 3.3 Core Profile.
- Shaders GLSL para transformação e cor de sprites.

## Tecnologias Utilizadas

- **Linguagem**: C++17
- **Bibliotecas**:
  - OpenGL: Renderização gráfica.
  - GLFW: Gerenciamento de janelas e entrada.
  - GLEW: Carregamento de extensões OpenGL.
  - GLM: Matemática vetorial e matricial.
  - stb_image: Carregamento de texturas PNG.
- **Ferramentas**: CMake para build, MinGW para compilação.

## Estrutura do Projeto

```
space-invaders/
├── CMakeLists.txt          # Arquivo de build CMake
├── README.md               # Este arquivo
├── proposta.tex            # Proposta em LaTeX
├── include/                # Cabeçalhos
│   ├── GameObject.h        # Estrutura base para objetos do jogo
│   ├── Shader.h            # Classe para shaders
│   ├── SpriteRenderer.h    # Classe para renderização de sprites
│   └── Texture.h           # Classe para texturas
├── src/                    # Código-fonte
│   ├── main.cpp            # Loop principal do jogo
│   ├── Shader.cpp          # Implementação de Shader
│   ├── SpriteRenderer.cpp  # Implementação de SpriteRenderer
│   └── Texture.cpp         # Implementação de Texture
├── shaders/                # Shaders GLSL
│   ├── sprite.vs           # Vertex shader para sprites
│   └── sprite.fs           # Fragment shader para sprites
├── assets/                 # Texturas
│   ├── background.png      # Fundo do jogo
│   ├── player.png          # Sprite da nave do jogador
│   ├── invader.png         # Sprite dos invasores
│   └── bullet.png          # Sprite das balas
├── bin/                    # Executável compilado
├── build/                  # Arquivos de build
└── dependencias/           # Bibliotecas externas
    ├── glew/               # GLEW
    ├── glfw/               # GLFW
    ├── glm/                # GLM
    └── stb/                # stb_image
```

## Como Construir e Executar

### Pré-requisitos
- CMake (versão 3.1 ou superior)
- MinGW ou Visual Studio (para Windows)
- Bibliotecas: GLFW, GLEW, GLM, stb_image (incluídas na pasta `dependencias/`)

### Passos para Build
1. Clone ou baixe o projeto.
2. Navegue para a pasta raiz do projeto.
3. Execute:
   ```
   mkdir build
   cd build
   cmake ..
   cmake --build .
   ```
4. O executável será gerado em `bin/SpaceInvaders.exe`.

### Execução
- Execute `bin/SpaceInvaders.exe`.
- Controles:
  - WASD ou setas: Movimento do jogador.
  - Barra de espaço: Atirar.
  - R: Reiniciar (quando o jogo acabar).
  - ESC: Sair.

## Explicação Técnica

### Arquitetura do Código
- **GameObject**: Estrutura base com posição, tamanho, velocidade, textura e vidas. Usada para jogador, invasores e balas.
- **Bullet**: Herda de GameObject, adiciona velocidade e flag de origem (jogador ou invasor).
- **Shader**: Carrega e compila shaders GLSL, fornece métodos para setar uniforms.
- **SpriteRenderer**: Configura VAO/VBO para quadrados texturizados, desenha sprites com transformação (translação, rotação, escala).
- **Texture2D**: Carrega imagens PNG com stb_image, configura texturas OpenGL.

### Loop Principal (main.cpp)
1. Inicialização: Janela GLFW, contexto OpenGL, shaders, texturas, objetos do jogo.
2. Loop:
   - Entrada: Processa teclas para movimento e tiro.
   - Atualização: Move objetos, verifica colisões, remove objetos destruídos.
   - Renderização: Limpa tela, desenha sprites, troca buffers.
   - Verificação de fim: Vitória se invasores acabarem, derrota se vidas do jogador acabarem.
3. Reinício: Ao pressionar 'R', reseta estado do jogo.

### Renderização
- Projeção ortográfica 2D (0 a 800 em X, 600 a 0 em Y).
- Sprites desenhados como quadrados com texturas.
- Fundo muda de cor baseado no estado do jogo.

### Sistema de Vidas
- Jogador: 3 vidas, perde uma por bala inimiga.
- Invasores: 3 vidas cada, perde uma por bala do jogador.
- Visual: Ícones de vida no canto superior esquerdo (usando sprite do jogador).

## Possíveis Melhorias
- Adicionar sons (efeitos e música).
- Implementar texto na tela (usando FreeType ou sprites).
- Adicionar níveis com dificuldade crescente.
- Otimizar performance para mais objetos.
