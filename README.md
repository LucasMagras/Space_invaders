# Space Invaders - Implementação Avançada em C++ com OpenGL

Este é um projeto de implementação avançada do clássico jogo Space Invaders em C++ utilizando OpenGL para renderização gráfica. O jogo vai além da experiência original, oferecendo um sistema completo de níveis progressivos, chefes desafiadores, power-ups diversos com efeitos permanentes e temporários, e mecânicas de jogabilidade profundas.

## Funcionalidades Principais

### Jogabilidade
- **Jogador**: Nave controlada pelo usuário na parte inferior da tela.
  - Movimento: WASD ou setas (esquerda/direita/cima/baixo).
  - Limitação: Não sai da tela.
  - Vidas: 3 vidas base (expansível com power-ups), exibidas visualmente no canto inferior esquerdo.
  - Tiro: Barra de espaço, com cooldown ajustável (0.4s base, reduzível com power-ups).
  - Escudo: Ativável com 'E' (se disponível no inventário), absorve dano por 10 segundos.

- **Invasores**: Formação dinâmica de invasores, aumentando com o nível.
  - Movimento: Lateral (esquerda/direita), descem ao tocar bordas.
  - Vidas: Aumentam com o nível (3 base + nível/2).
  - Tiro: Atiram aleatoriamente com intervalo decrescente por nível.

- **Chefes**: Aparecem em níveis específicos (4, 7, 10).
  - **Chefe Inicial** (Nível 4): 50 vidas, dano 1.
  - **Chefe Intermediário** (Nível 7): 100 vidas, dano 2.
  - **Chefe Final** (Nível 10): 150 vidas, dano 3.
  - Movimento e tiro similares aos invasores comuns, mas mais resistentes.

- **Balas**:
  - Jogador: Balas maiores (20x30 pixels), velocidade para cima, dano ajustável.
  - Invasores/Chefes: Balas para baixo, dano baseado no tipo de inimigo.
  - Remoção automática ao sair da tela ou colidir.

- **Power-ups**: Coletáveis que caem dos inimigos derrotados (33% de chance).
  - **Vida**: Restaura uma vida do jogador (máximo baseado em power-ups permanentes).
  - **Escudo**: Ativa escudo temporário (10s) ou adiciona ao inventário.
  - **Dano**: Aumenta dano temporário (+1) ou permanente.
  - **Cadência de Tiro**: Boost temporário (2x velocidade) ou permanente.

- **Sistema de Níveis**: 10 níveis progressivos.
  - Níveis 1-3, 5-6, 8-9: Invasores comuns (5-17 inimigos).
  - Níveis 4, 7, 10: Chefes únicos.
  - Dificuldade crescente: Mais inimigos, velocidade aumentada, tiro mais frequente.
  - Seleção de power-up permanente após níveis 3 e 6.

- **Colisões**:
  - Sistema AABB (Axis-Aligned Bounding Box).
  - Balas do jogador reduzem vidas dos inimigos.
  - Balas dos inimigos reduzem vidas do jogador (escudo absorve).
  - Colisão direta jogador-inimigo causa dano.

- **Estados de Jogo**:
  - **Jogando**: Fundo azul escuro, jogo ativo.
  - **Seleção de Power-up**: Após níveis 3 e 6, escolha permanente.
  - **Vitória**: Fundo verde, sprite da nave no centro (nível 10 completo).
  - **Game Over**: Fundo vermelho, sprite do invasor no centro.
  - Reinício: Pressione 'R' para reiniciar completamente.

### Visual
- Sprites para fundo, jogador, invasores, chefes, balas e power-ups.
- Renderização com OpenGL 3.3 Core Profile.
- Shaders GLSL para transformação e cor de sprites.
- HUD: Vidas do jogador, escudo ativo.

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
├── TODO.md                 # Lista de tarefas (gerado durante desenvolvimento)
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
├── img/                    # Texturas fonte
│   ├── background.png      # Fundo do jogo
│   ├── player.png          # Sprite da nave do jogador
│   ├── invader.png         # Sprite dos invasores
│   ├── bullet.png          # Sprite das balas
│   ├── early_boss.png      # Sprite do chefe inicial
│   ├── mid_boss.png        # Sprite do chefe intermediário
│   ├── final_boss.png      # Sprite do chefe final
│   ├── vida.png            # Power-up de vida
│   ├── escudo.png          # Power-up de escudo
│   ├── espada.png          # Power-up de dano
│   └── raio.png            # Power-up de cadência de tiro
├── bin/                    # Executável compilado e assets
├── build/                  # Arquivos de build
└── dependencias/           # Bibliotecas externas
    ├── glew/               # GLEW
    ├── glfw/               # GLFW
    ├── glm/               # GLM
    └── stb/               # stb_image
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
  - E: Usar escudo (se disponível).
  - R: Reiniciar (quando o jogo acabar).
  - ESC: Sair.

## Explicação Técnica

### Arquitetura do Código
- **GameObject**: Estrutura base com posição, tamanho, textura, vidas, dano e flags (boss, destruído).
- **Bullet**: Herda de GameObject, adiciona velocidade e origem (jogador/inimigo).
- **PowerUp**: Herda de GameObject, adiciona tipo e velocidade de queda.
- **Shader**: Carrega e compila shaders GLSL, fornece métodos para setar uniforms.
- **SpriteRenderer**: Configura VAO/VBO para quadrados texturizados, desenha sprites com transformação.
- **Texture2D**: Carrega imagens PNG com stb_image, configura texturas OpenGL.

### Loop Principal (main.cpp)
1. **Inicialização**: Janela GLFW, contexto OpenGL, shaders, texturas, objetos do jogo.
2. **Loop**:
   - **Entrada**: Processa teclas para movimento, tiro e escudo.
   - **Atualização**: Move objetos, verifica colisões, atualiza timers, remove objetos destruídos.
   - **Renderização**: Limpa tela, desenha sprites baseado no estado, troca buffers.
   - **Transições**: Verifica fim de nível, vitória/derrota, seleção de power-ups.
3. **Reinício**: Ao pressionar 'R', reseta estado completo do jogo.

### Sistema de Níveis e Chefes
- **Configuração**: `setupLevel()` define inimigos baseado no nível.
- **Progressão**: Velocidade e frequência de tiro aumentam com o nível.
- **Chefes**: Substituem formação normal em níveis específicos, com vidas e dano elevados.

### Sistema de Power-ups
- **Temporários**: Ativados por coleta, duram 10 segundos (escudo, dano, cadência).
- **Permanentes**: Escolhidos em telas de seleção, afetam atributos base.
- **Inventário**: Escudos podem ser armazenados para uso posterior.

### Renderização
- Projeção ortográfica 2D (0-800 x 0-600).
- Sprites como quadrados texturizados com transformação (translação, escala).
- Fundo muda de cor baseado no estado do jogo.
- HUD renderizada com sprites do jogador para vidas.

### Otimizações
- Remoção eficiente de objetos destruídos usando `std::remove_if`.
- Colisões AABB simples e eficientes.
- Texturas carregadas uma vez na inicialização.
