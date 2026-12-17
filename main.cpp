#include "raylib.h"

struct Bola {
    float x;
    float y;
    float velocidadeX;
    float velocidadeY;
    float raio;
};

void resetarBola(Bola *bola, int *pontosJogador1, int *pontosJogador2, int larguraTela, int alturaTela){

    if((bola->x + bola->raio > larguraTela)){
            (*pontosJogador1)++;
            bola->x = larguraTela / 2.0f;
            bola->y = alturaTela / 2.0f;
            bola->velocidadeX *= -1.0f;
        }

        if((bola->x - bola->raio < 0)){
            (*pontosJogador2)++;
            bola->x = larguraTela / 2.0f;
            bola->y = alturaTela / 2.0f;
            bola->velocidadeX *= -1.0f;
        }

}

enum EstadoJogo{

    TELA_INICIAL,
    JOGANDO,
    FIM_DE_JOGO

};

int main(){

    const int larguraTela = 800;
    const int alturaTela = 450;

    InitWindow(larguraTela, alturaTela, "Programa");
    SetTargetFPS(60);

    Bola bola = {400, 225, 400, 350, 10};

    Rectangle raquete1 = {30, 175, 15, 100};
    Rectangle raquete2 = {larguraTela - 30 - 15, 175, 15, 100};


    float velocidadeRaquete1 = 400.0f;
    float velocidadeRaquete2 = 400.0f;

    int pontosJogador1 = 0;
    int pontosJogador2 = 0;

    EstadoJogo estadoAtual = TELA_INICIAL;

    while(!WindowShouldClose()){

        float dt = GetFrameTime();

        if (dt > 0.05f) dt = 0.05f;

        switch(estadoAtual){
            case TELA_INICIAL:
                if(IsKeyPressed(KEY_ENTER)){
                    estadoAtual = JOGANDO;
                }
            break;

            case JOGANDO:

        bola.x += bola.velocidadeX * dt;
        bola.y += bola.velocidadeY * dt;

        if(IsKeyDown(KEY_W)){
            raquete1.y -=velocidadeRaquete1 * dt;
        }

        if(IsKeyDown(KEY_S)){
            raquete1.y += velocidadeRaquete1 * dt;
        }

        if(IsKeyDown(KEY_UP)){
            raquete2.y -= velocidadeRaquete2 * dt;
        }

        if(IsKeyDown(KEY_DOWN)){
            raquete2.y += velocidadeRaquete2 * dt;
        }

        if((raquete2.y < 0)){
            raquete2.y = 0;
        }

        if(raquete2.y + raquete2.height > alturaTela){
            raquete2.y = alturaTela - raquete2.height;
        }

        if((raquete1.y < 0)){
            raquete1.y = 0;
        }

        if((raquete1.y + raquete1.height > alturaTela)){
            raquete1.y = alturaTela - raquete1.height;
        }

        if(CheckCollisionCircleRec({bola.x, bola.y}, bola.raio, raquete1)){
            if(bola.y < raquete1.y){
                bola.y = raquete1.y - bola.raio;
                bola.velocidadeY *= -1.0f;
            }else if(bola.y > raquete1.y + raquete1.height){
                bola.y = raquete1.y + raquete1.height + bola.raio;
                bola.velocidadeY *= -1.0f;
            }else{
                bola.x = raquete1.x + raquete1.width + bola.raio;
                bola.velocidadeX *= -1.0f;
            }
        }

        if(CheckCollisionCircleRec({bola.x, bola.y}, bola.raio, raquete2)){
            if(bola.y < raquete2.y){
                bola.y = raquete2.y - bola.raio;
                bola.velocidadeY *= -1.0f;
            }else if(bola.y > raquete2.y + raquete2.height){
                bola.y = raquete2.y + raquete2.height + bola.raio;
                bola.velocidadeY *= -1.0f;
            }else{
                bola.x = raquete2.x - bola.raio;
                bola.velocidadeX *= -1.0f;
            }
        }

        resetarBola(&bola, &pontosJogador1, &pontosJogador2, larguraTela, alturaTela);

        if((bola.y + bola.raio >= alturaTela) || (bola.y - bola.raio <= 0)){
            bola.velocidadeY *= -1.0f;
        }

        if(pontosJogador1 >= 5 || pontosJogador2 >= 5){
            estadoAtual = FIM_DE_JOGO;
        }

        break;

        case FIM_DE_JOGO:

            if(IsKeyPressed(KEY_ENTER)){
                pontosJogador1 = 0;
                pontosJogador2 = 0;
                bola.x = larguraTela / 2.0f;
                bola.y = alturaTela / 2.0f;
                estadoAtual = JOGANDO;
            }

        break;

        }

        BeginDrawing();
            ClearBackground(RAYWHITE);

        switch(estadoAtual){

            case TELA_INICIAL:

                DrawText("Pong", 40, 20, 20, BLACK);
                DrawText("Pressione ENTER para jogar", 40, 60, 40, BLACK);

            break;

            case JOGANDO:

                DrawRectangle(raquete1.x, raquete1.y, raquete1.width, raquete1.height, BLACK);
                DrawRectangle(raquete2.x, raquete2.y, raquete2.width, raquete2.height, BLACK);
                DrawText(TextFormat("%i", pontosJogador1), larguraTela / 4, 20, 40, DARKGRAY);
                DrawText(TextFormat("%i", pontosJogador2), (larguraTela * 3) / 4, 20, 40, DARKGRAY);
                DrawLine(larguraTela / 2, 0, larguraTela / 2, alturaTela, LIGHTGRAY);
                DrawCircle((int)bola.x, (int)bola.y, bola.raio, BLUE);

            break;

            case FIM_DE_JOGO:

                if(pontosJogador1 > pontosJogador2){
                    DrawText("Jogador 1 Venceu!", 20, 20, 20, BLACK);
                }else{
                    DrawText("Jogador 2 Venceu!", 20, 20, 20, BLACK);
                }

                DrawText("Pressione ENTER para jogar novamente", 50, 50, 20, BLACK);

            break;

        }

            
        EndDrawing();

    }

    CloseWindow();
    return 0;

}