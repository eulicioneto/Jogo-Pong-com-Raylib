# 🏓 Jogo Pong (C++ + Raylib)

Uma implementação clássica do jogo **Pong** para dois jogadores locais, desenvolvida em **C++** utilizando a biblioteca gráfica **[Raylib](https://www.raylib.com/)**.

O projeto conta com gerenciamento de estados (Tela Inicial, Jogando e Fim de Jogo), física baseada em *delta time* (`dt`), detecção de colisão entre círculo e retângulo, sistema de pontuação e reinício rápido de partida.

## 🎮 Controles

| Jogador | Mover para Cima | Mover para Baixo |
| :--- | :---: | :---: |
| **Jogador 1** (Esquerda) | `W` | `S` |
| **Jogador 2** (Direita) | `Seta para Cima (↑)` | `Seta para Baixo (↓)` |

* **Iniciar / Reiniciar jogo:** `ENTER`
* **Fechar jogo:** `ESC` ou clicar no `X` da janela

## ✨ Funcionalidades

* **Estados do Jogo (`EstadoJogo`)**:
  * `TELA_INICIAL`: Exibe o título e aguarda `ENTER` para começar.
  * `JOGANDO`: Executa a movimentação das raquetes, física da bola, colisões e placar em tempo real.
  * `FIM_DE_JOGO`: Declara o vencedor assim que um dos jogadores atinge **5 pontos** e permite reiniciar a partida.
* **Movimentação Suave**: Uso de `GetFrameTime()` (com limite máximo de `0.05s`) para garantir velocidade consistente independentemente da taxa de quadros.
* **Colisões Precisas**: Utiliza `CheckCollisionCircleRec` da Raylib para detectar impactos nas laterais e nas bordas superior/inferior das raquetes, evitando que a bola fique presa.

## ⚙️ Pré-requisitos

* Um compilador C++ (`g++` ou `clang++`).
* Biblioteca **Raylib** instalada no sistema.

## 🚀 Como Compilar e Executar

> **Nota:** Nos comandos abaixo, substitua `main.cpp` pelo nome real do seu arquivo de código-fonte (ex.: `pong.cpp`).

### 🐧 Linux (Ubuntu / Debian)

1. **Instale as dependências e a Raylib** (caso ainda não tenha):
   ```bash
   sudo apt update
   sudo apt install build-essential libraylib-dev
   ```

2. **Compile o código:**
   ```bash
   g++ main.cpp -o pong -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
   ```

3. **Execute o jogo:**
   ```bash
   ./pong
   ```

### 🪟 Windows (MinGW / w64devkit)

Se você instalou a Raylib pelo instalador oficial (que costuma vir com o `w64devkit` em `C:\raylib\w64devkit`), abra o terminal dele na pasta do projeto e execute:

1. **Compile o código:**
   ```bash
   g++ main.cpp -o pong.exe -I C:/raylib/raylib/src -L C:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
   ```
   *(Ajuste os caminhos após `-I` e `-L` caso sua Raylib esteja instalada em outra pasta).*

2. **Execute o jogo:**
   ```bash
   ./pong.exe
   ```

### 🍎 macOS (Homebrew)

1. **Instale a Raylib:**
   ```bash
   brew install raylib
   ```

2. **Compile e execute:**
   ```bash
   g++ main.cpp -o pong $(pkg-config --cflags --libs raylib) -framework CoreVideo -framework IOKit -framework Cocoa -framework GLUT -framework OpenGL
   ./pong
   ```

## 🛠️ Estrutura Básica do Código

* **`struct Bola`**: Armazena posição (`x`, `y`), velocidade (`velocidadeX`, `velocidadeY`) e `raio`.
* **`resetarBola(...)`**: Contabiliza o ponto quando a bola ultrapassa as bordas laterais, reposiciona a bola no centro da tela e inverte sua direção horizontal.
* **`enum EstadoJogo`**: Controla o fluxo entre `TELA_INICIAL`, `JOGANDO` e `FIM_DE_JOGO`.